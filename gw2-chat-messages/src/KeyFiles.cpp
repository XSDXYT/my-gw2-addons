// SPDX-License-Identifier: LGPL-3.0-only
#include "KeyFiles.h"

#include <atomic>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>

#include <windows.h>

#include "Globals.h"
#include "Localization.h" // TX
#include "PathText.h"
#include "Storage.h"

namespace fs = std::filesystem;

namespace
{
    // Set once at Init (render thread), before the first job is posted, and never changed after:
    // the writer job reads them as they are. The saved bindings' folder is looked up once there,
    // never per frame (SHGetKnownFolderPath).
    fs::path s_GameDir;
    fs::path s_SavedDir;

    // The newest table and its number (guarded by s_Mutex, held only to swap the pointer).
    std::mutex                               s_Mutex;
    std::shared_ptr<const GameBinds::Table>  s_Table = std::make_shared<GameBinds::Table>();
    std::atomic<uint32_t>                    s_Gen{0};
    // A read waiting or running, and a request made meanwhile (one more read). Changed only
    // under s_StateMutex, which is never held during file work.
    std::mutex                               s_StateMutex;
    std::atomic<bool>                        s_Reading{false};
    bool                                     s_Again = false;
    double                                   s_LastRequest = -1e9; // render thread

    // A file's identity, so an unchanged one isn't read again (writer thread only).
    struct Stamp
    {
        int64_t  Time = 0; // Unix seconds, 0: missing
        uint64_t Size = 0;
        bool operator==(const Stamp& o) const { return Time == o.Time && Size == o.Size; }
    };
    struct Cached
    {
        fs::path    Path;
        Stamp       At;
        bool        Ok = false;
        const char* Error = nullptr;
        std::vector<GameBinds::Action>    Actions;
        std::vector<GameBinds::AddonBind> Addons;
    };
    Cached s_Saved, s_Nexus, s_AddonsFile; // writer thread only

    Stamp StampOf(const fs::path& aFile)
    {
        Stamp s;
        WIN32_FILE_ATTRIBUTE_DATA d{};
        if (aFile.empty() || !GetFileAttributesExW(aFile.c_str(), GetFileExInfoStandard, &d)) return s;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) return s;
        ULARGE_INTEGER t;
        t.LowPart  = d.ftLastWriteTime.dwLowDateTime;
        t.HighPart = d.ftLastWriteTime.dwHighDateTime;
        // 100 ns steps since 1601 -> seconds since 1970.
        const int64_t secs = static_cast<int64_t>(t.QuadPart / 10000000ULL) - 11644473600LL;
        s.Time = secs > 0 ? secs : 1;
        s.Size = (static_cast<uint64_t>(d.nFileSizeHigh) << 32) | d.nFileSizeLow;
        return s;
    }

    // Reads a whole file, opened for reading only. False if it's too big or can't be read.
    bool ReadAll(const fs::path& aFile, uint64_t aSize, std::string& aText, const char*& aError)
    {
        if (aSize > GameBinds::kMaxFileBytes) { aError = TX("The file is too big (over 1 MB)."); return false; }
        std::ifstream in(aFile, std::ios::binary);
        if (!in) { aError = TX("The file couldn't be opened."); return false; }
        aText.assign(static_cast<size_t>(aSize), '\0');
        in.read(&aText[0], static_cast<std::streamsize>(aSize));
        aText.resize(static_cast<size_t>(in.gcount()));
        if (in.bad()) { aError = TX("The file couldn't be read."); return false; }
        return true;
    }

    // The newest .xml directly in the game's InputBinds folder (at most kMaxSavedFiles looked at).
    fs::path NewestSaved(const fs::path& aDir)
    {
        fs::path best;
        int64_t bestTime = 0;
        std::error_code ec;
        size_t seen = 0;
        for (fs::directory_iterator it(aDir, ec), end; !ec && it != end; it.increment(ec))
        {
            if (++seen > GameBinds::kMaxSavedFiles) break;
            const fs::path& p = it->path();
            std::wstring ext = p.extension().wstring();
            for (wchar_t& c : ext) c = static_cast<wchar_t>(towlower(c));
            if (ext != L".xml") continue;
            const Stamp s = StampOf(p);
            if (s.Time > bestTime)
            {
                bestTime = s.Time;
                best     = p;
            }
        }
        return best;
    }

    uint16_t ScanToVk(uint16_t aCode)
    {
        // A code above 0xFF is taken as an extended key (the 0xE0 prefix).
        const UINT code = aCode > 0xFF ? (0xE000u | (aCode & 0xFFu)) : aCode;
        return static_cast<uint16_t>(MapVirtualKeyW(code, MAPVK_VSC_TO_VK_EX));
    }

    // Brings a cached file up to date: read and parsed again only when its stamp changed (true).
    bool Update(Cached& aCache, const fs::path& aFile, bool aAddons)
    {
        const Stamp now = StampOf(aFile);
        if (aFile == aCache.Path && now == aCache.At) return false;
        aCache = Cached{};
        aCache.Path = aFile;
        aCache.At   = now;
        if (!now.Time) return true; // missing: not a problem
        std::string text;
        if (!ReadAll(aFile, now.Size, text, aCache.Error)) return true;
        aCache.Ok = aAddons ? GameBinds::ParseAddonBinds(text, ScanToVk, aCache.Addons, aCache.Error)
                            : GameBinds::ParseXml(text, aCache.Actions, aCache.Error);
        if (!aCache.Ok)
            LogF(LOGL_WARNING, "Game keys: %s can't be used: %s", PathText::Utf8(aFile.filename()).c_str(), aCache.Error);
        return true;
    }

    void AddProblem(GameBinds::Table& aTable, const Cached& aCache)
    {
        if (aCache.At.Time && !aCache.Ok && aCache.Error)
            aTable.Problems.push_back({PathText::Utf8(aCache.Path.filename()), aCache.Error});
    }

    bool s_FirstRead = true;     // writer thread only
    bool s_SavedDirFound = false; // writer thread only

    // One read: a new table only when a file changed (or the folder appeared or went).
    void ReadOnce(const fs::path& aGameDir, const fs::path& aSavedDir)
    {
        std::error_code ec;
        const bool dirFound = !aSavedDir.empty() && fs::is_directory(aSavedDir, ec);
        bool changed = Update(s_Saved, dirFound ? NewestSaved(aSavedDir) : fs::path(), false);
        const fs::path nexus = aGameDir.empty() ? fs::path() : aGameDir / L"addons" / L"Nexus";
        changed |= Update(s_Nexus, nexus.empty() ? fs::path() : nexus / L"GameBinds.xml", false);
        changed |= Update(s_AddonsFile, nexus.empty() ? fs::path() : nexus / L"InputBinds.json", true);
        changed |= dirFound != s_SavedDirFound;
        if (!changed && !s_FirstRead) return;
        s_FirstRead     = false;
        s_SavedDirFound = dirFound;

        auto t = std::make_shared<GameBinds::Table>();
        t->SavedTime  = s_Saved.Ok ? s_Saved.At.Time : 0;
        t->NexusTime  = s_Nexus.Ok ? s_Nexus.At.Time : 0;
        t->AddonsTime = s_AddonsFile.Ok ? s_AddonsFile.At.Time : 0;
        t->Source     = GameBinds::Pick(t->SavedTime, t->NexusTime);
        switch (t->Source)
        {
        case GameBinds::ESource::Saved:
            t->SourceTime = t->SavedTime;
            t->SavedName  = PathText::Utf8(s_Saved.Path.filename());
            t->Game       = GameBinds::FromSaved(s_Saved.Actions);
            break;
        case GameBinds::ESource::Nexus:
            t->SourceTime = t->NexusTime;
            t->Game       = GameBinds::FromFull(s_Nexus.Actions);
            break;
        case GameBinds::ESource::Defaults: break;
        }
        t->AddonsRead    = s_AddonsFile.Ok;
        t->Addons        = s_AddonsFile.Addons;
        t->SavedDirFound = dirFound;
        AddProblem(*t, s_Saved);
        AddProblem(*t, s_Nexus);
        AddProblem(*t, s_AddonsFile);
        {
            std::lock_guard<std::mutex> lock(s_Mutex);
            s_Table = std::move(t);
        }
        s_Gen++;
    }

    // The writer job: everything it uses is passed in or lives in this file. A request made
    // while it runs (Read them again just after Save Bindings) reads once more.
    void ReadJob()
    {
        struct Done // a read that throws: a later Refresh can start one again
        {
            bool Finished = false;
            ~Done()
            {
                if (Finished) return;
                std::lock_guard<std::mutex> lock(s_StateMutex);
                s_Again   = false;
                s_Reading = false;
            }
        } done;
        for (;;)
        {
            ReadOnce(s_GameDir, s_SavedDir);
            std::lock_guard<std::mutex> lock(s_StateMutex);
            if (s_Again)
            {
                s_Again = false; // asked meanwhile: once more
                continue;
            }
            s_Reading     = false; // under the lock: a request from now on posts a new job
            done.Finished = true;
            return;
        }
    }

    fs::path SavedDirOf(const fs::path& aDocuments)
    {
        return aDocuments.empty() ? fs::path() : aDocuments / L"Guild Wars 2" / L"InputBinds";
    }
}

void KeyFiles::Init()
{
    const char* dir = g_Api ? g_Api->Paths_GetGameDirectory() : nullptr;
    s_GameDir  = dir ? PathText::FromUtf8(dir) : fs::path();
    s_SavedDir = SavedDirOf(Storage::DocumentsDir()); // once, at load
    s_LastRequest = -1e9;
    Refresh(0.0, 0.0);
}

void KeyFiles::Shutdown()
{
    std::lock_guard<std::mutex> lock(s_Mutex);
    s_Table = std::make_shared<GameBinds::Table>();
}

void KeyFiles::Refresh(double aNow, double aMaxAgeSec)
{
    if (aMaxAgeSec > 0 && aNow - s_LastRequest < aMaxAgeSec) return;
    s_LastRequest = aNow;
    {
        std::lock_guard<std::mutex> lock(s_StateMutex);
        if (s_Reading)
        {
            s_Again = true; // the running read goes once more
            return;
        }
        s_Reading = true;
    }
    Storage::Post([] { ReadJob(); }, "game_keys");
}

std::shared_ptr<const GameBinds::Table> KeyFiles::Current()
{
    std::lock_guard<std::mutex> lock(s_Mutex);
    return s_Table;
}

uint32_t KeyFiles::Gen() { return s_Gen; }
bool     KeyFiles::Reading() { return s_Reading; }

fs::path KeyFiles::SavedFolder() { return s_SavedDir; }
fs::path KeyFiles::NexusFolder() { return s_GameDir.empty() ? fs::path() : s_GameDir / L"addons" / L"Nexus"; }
