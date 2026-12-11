// SPDX-License-Identifier: LGPL-3.0-only
#include "Checklist.h"

// Only in builds made on the owner's PC, and the unit tests (Checklist.h).
#if defined(CHATMSG_PERF_RECORDER) || defined(CHATMSG_UNIT_TESTS)

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>

#include <nlohmann/json.hpp>

#include "Localization.h"

namespace Checklist
{
    const char kMarker[] = "CHATMSG-TEST-CHECKLIST: built locally";

    namespace
    {
        std::vector<std::string> Lines(const std::string& aText)
        {
            std::vector<std::string> out;
            size_t start = 0;
            while (start <= aText.size())
            {
                size_t end = aText.find('\n', start);
                if (end == std::string::npos) end = aText.size();
                std::string line = aText.substr(start, end - start);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                out.push_back(line);
                if (end == aText.size()) break;
                start = end + 1;
            }
            return out;
        }

        bool StartsWith(const std::string& aText, const char* aPrefix)
        {
            return aText.rfind(aPrefix, 0) == 0;
        }

        std::string Trim(const std::string& aText)
        {
            size_t a = 0, b = aText.size();
            while (a < b && std::isspace(static_cast<unsigned char>(aText[a]))) a++;
            while (b > a && std::isspace(static_cast<unsigned char>(aText[b - 1]))) b--;
            return aText.substr(a, b - a);
        }

        // Lines joined back, without blank lines at the start or end.
        std::string Join(const std::vector<std::string>& aLines)
        {
            size_t a = 0, b = aLines.size();
            while (a < b && Trim(aLines[a]).empty()) a++;
            while (b > a && Trim(aLines[b - 1]).empty()) b--;
            std::string out;
            for (size_t i = a; i < b; i++)
            {
                if (i > a) out += '\n';
                out += aLines[i];
            }
            return out;
        }

        bool IsUpper(char c) { return c >= 'A' && c <= 'Z'; }
        bool IsDigit(char c) { return c >= '0' && c <= '9'; }
        bool IsLower(char c) { return c >= 'a' && c <= 'z'; }

        // A check id at aText[aPos]: 1-2 capitals, digits, an optional small letter ("A1", "J3b",
        // "AA12"). Returns its length, or 0.
        size_t IdAt(const std::string& aText, size_t aPos)
        {
            size_t i = aPos;
            while (i < aText.size() && i - aPos < 2 && IsUpper(aText[i])) i++;
            if (i == aPos) return 0;
            const size_t digits = i;
            while (i < aText.size() && IsDigit(aText[i])) i++;
            if (i == digits) return 0;
            if (i < aText.size() && IsLower(aText[i])) i++;
            return i - aPos;
        }

        bool ValidId(const std::string& aId)
        {
            return !aId.empty() && aId.size() <= 8 && IdAt(aId, 0) == aId.size();
        }

        // "**A1. Loading.** Start the game..." -> id, title and the rest of the line. A check may
        // have no title: "**E1.** Add a Squad line...".
        bool ParseCheckLine(const std::string& aLine, std::string& aId, std::string& aTitle, std::string& aRest)
        {
            if (!StartsWith(aLine, "**")) return false;
            const size_t idLen = IdAt(aLine, 2);
            if (idLen == 0 || aLine.size() < 2 + idLen + 3 || aLine[2 + idLen] != '.') return false;
            if (aLine.compare(3 + idLen, 2, "**") == 0)
            {
                aId = aLine.substr(2, idLen);
                aTitle.clear();
                aRest = Trim(aLine.substr(5 + idLen));
                return true;
            }
            if (aLine[3 + idLen] != ' ') return false;
            const size_t close = aLine.find("**", 4 + idLen);
            if (close == std::string::npos) return false;
            aId    = aLine.substr(2, idLen);
            aTitle = Trim(aLine.substr(4 + idLen, close - 4 - idLen));
            if (!aTitle.empty() && aTitle.back() == '.') aTitle.pop_back();
            aRest = Trim(aLine.substr(close + 2));
            return true;
        }

        // "### Y. The Settings window" -> "Y", "The Settings window".
        bool ParseSessionLine(const std::string& aLine, std::string& aLetter, std::string& aTitle)
        {
            if (!StartsWith(aLine, "### ")) return false;
            size_t i = 4;
            while (i < aLine.size() && i - 4 < 2 && IsUpper(aLine[i])) i++;
            if (i == 4 || i + 1 >= aLine.size() || aLine[i] != '.' || aLine[i + 1] != ' ') return false;
            aLetter = aLine.substr(4, i - 4);
            aTitle  = Trim(aLine.substr(i + 2));
            return true;
        }

        // A markdown table row's cells, trimmed ("| a | b |" -> {"a", "b"}).
        std::vector<std::string> Cells(const std::string& aLine)
        {
            std::vector<std::string> out;
            std::string t = Trim(aLine);
            if (t.size() < 2 || t.front() != '|' || t.back() != '|') return out;
            t = t.substr(1, t.size() - 2);
            size_t start = 0;
            while (true)
            {
                const size_t bar = t.find('|', start);
                out.push_back(Trim(t.substr(start, bar == std::string::npos ? std::string::npos : bar - start)));
                if (bar == std::string::npos) break;
                start = bar + 1;
            }
            return out;
        }

        std::string Unquote(const std::string& aCell) // "`welcome.png`" -> "welcome.png"
        {
            if (aCell.size() >= 2 && aCell.front() == '`' && aCell.back() == '`') return aCell.substr(1, aCell.size() - 2);
            return aCell;
        }

        const char* ResultName(EResult aResult)
        {
            switch (aResult)
            {
            case EResult::Pass: return "pass";
            case EResult::Fail: return "fail";
            case EResult::Skip: return "skip";
            default:            return "";
            }
        }

        bool ValidFileName(const std::string& aName)
        {
            if (aName.empty() || aName.size() > 80) return false;
            for (const char c : aName)
                if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '-' || c == '_' || c == '.')) return false;
            return true;
        }

        bool ValidHash(const std::string& aHash)
        {
            if (aHash.size() != 16) return false;
            for (const char c : aHash)
                if (!std::isxdigit(static_cast<unsigned char>(c))) return false;
            return true;
        }

        // A field of an object, only when it has the expected type (value() throws on another).
        std::string StringField(const nlohmann::json& aObject, const char* aKey)
        {
            const auto f = aObject.find(aKey);
            return f != aObject.end() && f->is_string() ? f->get<std::string>() : std::string();
        }

        bool BoolField(const nlohmann::json& aObject, const char* aKey)
        {
            const auto f = aObject.find(aKey);
            return f != aObject.end() && f->is_boolean() && f->get<bool>();
        }

        std::string CleanBuild(const std::string& aBuild)
        {
            std::string out;
            for (const char c : aBuild)
            {
                if (out.size() >= 64) break;
                if (static_cast<unsigned char>(c) >= 0x20 && c != 0x7f) out += c;
            }
            return out;
        }
    }

    std::string HashOf(const std::string& aText)
    {
        uint64_t h = 1469598103934665603ULL; // FNV-1a
        for (const char c : aText)
        {
            h ^= static_cast<unsigned char>(c);
            h *= 1099511628211ULL;
        }
        char buf[17];
        std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(h));
        return buf;
    }

    std::vector<std::string> Commands(const std::string& aMarkdown)
    {
        std::vector<std::string> out;
        size_t at = 0;
        while (out.size() < 8)
        {
            const size_t open = aMarkdown.find('`', at);
            if (open == std::string::npos) break;
            const size_t close = aMarkdown.find('`', open + 1);
            if (close == std::string::npos) break;
            at = close + 1;
            std::string span = aMarkdown.substr(open + 1, close - open - 1);
            // A span broken over two lines of the file.
            for (char& c : span)
                if (c == '\r' || c == '\n') c = ' ';
            std::string squeezed;
            for (const char c : span)
                if (!(c == ' ' && !squeezed.empty() && squeezed.back() == ' ')) squeezed += c;
            const size_t a = squeezed.find_first_not_of(' ');
            const size_t b = squeezed.find_last_not_of(' ');
            if (a == std::string::npos) continue;
            squeezed = squeezed.substr(a, b - a + 1);
            const bool isPs = squeezed.compare(0, 11, "powershell ") == 0;
            const size_t ps1 = squeezed.find(".ps1");
            const bool isScript = ps1 != std::string::npos && (ps1 + 4 == squeezed.size() || squeezed[ps1 + 4] == ' ') &&
                                  squeezed.find(' ') >= ps1; // the script comes first: "tools\x.ps1 -Key F1"
            if (!isPs && !isScript) continue;
            if (std::find(out.begin(), out.end(), squeezed) == out.end()) out.push_back(squeezed);
        }
        return out;
    }

    std::string FillCommand(const std::string& aCommand, const std::string& aAddonDir)
    {
        std::string cmd = aCommand.compare(0, 11, "powershell ") == 0
                              ? aCommand
                              : "powershell -NoProfile -ExecutionPolicy Bypass -File " + aCommand;
        std::string out;
        size_t i = 0;
        while (i < cmd.size())
        {
            const size_t end = std::min(cmd.find(' ', i), cmd.size());
            std::string word = cmd.substr(i, end - i);
            const size_t tag = word.find("<addon>");
            if (tag != std::string::npos)
            {
                word.replace(tag, 7, aAddonDir);
                // Single quotes, so PowerShell takes the folder as it is: no $ expansion, no ; or &
                // ending the command (SEC-039). A ' inside is doubled.
                const bool plain = std::all_of(word.begin(), word.end(), [](char c) {
                    return std::isalnum(static_cast<unsigned char>(c)) || (c != '\0' && std::strchr("_-.:\\/", c) != nullptr);
                });
                if (!plain)
                {
                    std::string q = "'";
                    for (const char c : word) q += c == '\'' ? std::string("''") : std::string(1, c);
                    word = q + "'";
                }
            }
            if (!out.empty()) out += ' ';
            out += word;
            i = end + 1;
        }
        return out;
    }

    std::string Plain(const std::string& aMarkdown)
    {
        std::string out;
        out.reserve(aMarkdown.size());
        for (size_t i = 0; i < aMarkdown.size(); i++)
        {
            const char c = aMarkdown[i];
            if (c == '`') continue;
            if (c == '*' && i + 1 < aMarkdown.size() && aMarkdown[i + 1] == '*') { i++; continue; }
            if (c == '*' && i + 1 < aMarkdown.size() && aMarkdown[i + 1] == '(') continue; // *(new ...)*
            if (c == '*' && i > 0 && aMarkdown[i - 1] == ')') continue;
            out += c;
        }
        return out;
    }

    std::string Reflow(const std::string& aText)
    {
        std::string out;
        bool inFence  = false;
        bool joinable = false; // the last line is text or a list item: a text line continues it
        bool first    = true;
        for (const std::string& raw : Lines(aText))
        {
            const std::string t = Trim(raw);
            const bool fence = StartsWith(t, "```");
            if (fence) inFence = !inFence;
            size_t digits = 0;
            while (digits < t.size() && IsDigit(t[digits])) digits++;
            const bool item = StartsWith(t, "- ") || StartsWith(t, "* ") ||
                              (digits > 0 && digits <= 3 && t.compare(digits, 2, ". ") == 0);
            const bool text = !fence && !inFence && !t.empty() && !item && !StartsWith(t, "|") && !StartsWith(t, "#") &&
                              !StartsWith(t, "Needs:");
            if (text && joinable)
            {
                out += ' ';
                out += t;
                continue;
            }
            if (!first) out += '\n';
            first = false;
            out += text ? t : raw;
            joinable = text || item;
        }
        return out;
    }

    std::string CleanNote(const std::string& aNote)
    {
        std::string out;
        for (const char c : aNote)
            if (static_cast<unsigned char>(c) >= 0x20 && c != 0x7f) out += c;
        if (out.size() > kMaxNote)
        {
            size_t cut = kMaxNote;
            while (cut > 0 && (static_cast<unsigned char>(out[cut]) & 0xC0) == 0x80) cut--; // not inside a character
            out.resize(cut);
        }
        return out;
    }

    Tests ParseTests(const std::string& aMarkdown)
    {
        Tests t;
        const std::vector<std::string> lines = Lines(aMarkdown);
        std::map<std::string, std::string> needs; // from the Progress table, by session letter
        enum class EPart { Before, Progress, Sessions, Template, After } part = EPart::Before;
        int priority = 0;
        Session* session = nullptr;
        Check* check = nullptr;
        std::vector<std::string> body;
        bool inCode = false;

        auto finishBody = [&] {
            if (check)
            {
                const std::string raw = Join(body);
                check->Text = Reflow(Plain(raw));
                check->Hash = HashOf(check->Id + "\n" + check->Title + "\n" + raw);
                // "**A1. Loading.** *(re-test, 2026-12-03: why)* ...": moved back from Done.
                const size_t first = raw.find_first_not_of(" \t");
                check->Retest = first != std::string::npos && raw.compare(first, 9, "*(re-test") == 0;
                check->Commands = Commands(raw);
            }
            else if (session)
            {
                session->Intro    = Reflow(Plain(Join(body)));
                session->Commands = Commands(Join(body));
            }
            body.clear();
        };

        for (const std::string& line : lines)
        {
            if (part == EPart::Template)
            {
                if (StartsWith(line, "```"))
                {
                    if (inCode) { part = EPart::After; continue; }
                    inCode = true;
                    continue;
                }
                if (inCode) t.Template.push_back(line);
                continue;
            }
            if (part == EPart::After) break;
            if (StartsWith(line, "## "))
            {
                if (part == EPart::Sessions) finishBody();
                session = nullptr;
                check   = nullptr;
                if (StartsWith(line, "## Progress")) part = EPart::Progress;
                else if (StartsWith(line, "## Priority "))
                {
                    part = EPart::Sessions;
                    priority = std::atoi(line.c_str() + 12);
                }
                else if (StartsWith(line, "## Report template")) part = EPart::Template;
                else if (part == EPart::Progress) part = EPart::Before;
                else if (part == EPart::Sessions) part = EPart::Before;
                continue;
            }
            if (part == EPart::Progress)
            {
                // | 15 | Y. The Settings window | 3 | needs | state |
                const std::vector<std::string> c = Cells(line);
                if (c.size() >= 5)
                {
                    const size_t dot = c[1].find(". ");
                    if (dot != std::string::npos && dot <= 2) needs[c[1].substr(0, dot)] = Plain(c[3]);
                }
                continue;
            }
            if (part != EPart::Sessions) continue;
            std::string letter, title, id, rest;
            if (ParseSessionLine(line, letter, title))
            {
                finishBody();
                t.Sessions.push_back({});
                session = &t.Sessions.back();
                session->Letter   = letter;
                session->Title    = title;
                session->Priority = priority;
                check = nullptr;
                continue;
            }
            if (StartsWith(line, "### ")) // another kind of heading: ends the check
            {
                finishBody();
                session = nullptr;
                check   = nullptr;
                continue;
            }
            if (session && ParseCheckLine(line, id, title, rest))
            {
                finishBody();
                session->Checks.push_back({});
                check = &session->Checks.back();
                check->Id    = id;
                check->Title = title;
                if (!rest.empty()) body.push_back(rest);
                continue;
            }
            if (session) body.push_back(line);
        }
        if (part == EPart::Sessions) finishBody();
        for (Session& s : t.Sessions)
        {
            const auto n = needs.find(s.Letter);
            if (n != needs.end()) s.Needs = n->second;
        }
        return t;
    }

    std::vector<ShotGroup> ParseShots(const std::string& aMarkdown)
    {
        std::vector<ShotGroup> groups;
        std::map<std::string, std::string> retakes;
        const std::vector<std::string> lines = Lines(aMarkdown);
        enum class EPart { Before, List, Retakes, After } part = EPart::Before;
        ShotGroup* group = nullptr;
        std::vector<std::string> setup;

        for (const std::string& line : lines)
        {
            if (StartsWith(line, "## "))
            {
                if (group) group->Setup = Reflow(Plain(Join(setup)));
                group = nullptr;
                setup.clear();
                if (StartsWith(line, "## The list")) part = EPart::List;
                else if (StartsWith(line, "## Retakes")) part = EPart::Retakes;
                else if (part != EPart::Before) part = EPart::After;
                continue;
            }
            if (part == EPart::List)
            {
                if (StartsWith(line, "### "))
                {
                    if (group) group->Setup = Reflow(Plain(Join(setup)));
                    setup.clear();
                    groups.push_back({});
                    group = &groups.back();
                    group->Title = Trim(line.substr(4));
                    continue;
                }
                if (!group) continue;
                const std::vector<std::string> c = Cells(line);
                if (c.size() >= 5)
                {
                    if (!IsDigit(c[0].empty() ? 'x' : c[0][0])) continue; // the header and its --- line
                    Shot s;
                    s.Number = std::atoi(c[0].c_str());
                    s.File   = Unquote(c[1]);
                    s.What   = Plain(c[2]);
                    s.UsedIn = Plain(c[3]);
                    s.Status = Plain(c[4]);
                    s.Hash   = HashOf(line);
                    group->Shots.push_back(s);
                }
                else if (group->Shots.empty() && !StartsWith(Trim(line), "|")) setup.push_back(line);
            }
            else if (part == EPart::Retakes)
            {
                const std::vector<std::string> c = Cells(line);
                if (c.size() >= 2 && !c[0].empty() && c[0][0] == '`') retakes[Unquote(c[0])] = Plain(c[1]);
            }
        }
        if (group) group->Setup = Reflow(Plain(Join(setup)));

        // Keep what's still to take, with its retake note.
        std::vector<ShotGroup> out;
        for (ShotGroup& g : groups)
        {
            ShotGroup kept;
            kept.Title = g.Title;
            kept.Setup = g.Setup;
            for (Shot& s : g.Shots)
            {
                const bool captured = StartsWith(s.Status, "Captured");
                const bool retake   = s.Status.find("retake") != std::string::npos;
                if (captured && !retake) continue;
                const auto r = retakes.find(s.File);
                if (r != retakes.end())
                {
                    s.Retake = r->second;
                    s.Hash   = HashOf(s.Hash + "\n" + r->second);
                }
                kept.Shots.push_back(s);
            }
            if (!kept.Shots.empty()) out.push_back(kept);
        }
        return out;
    }

    bool ParseResults(const std::string& aJson, Results& aOut, std::string& aError)
    {
        aOut = {};
        if (aJson.size() > kMaxFile)
        {
            aError = TR("the file is bigger than 1 MB");
            return false;
        }
        const nlohmann::json j = nlohmann::json::parse(aJson, nullptr, false);
        if (j.is_discarded() || !j.is_object())
        {
            aError = TR("it isn't valid JSON");
            return false;
        }
        const auto checks = j.find("checks");
        if (checks != j.end() && checks->is_object())
            for (auto it = checks->begin(); it != checks->end(); ++it)
            {
                if (!ValidId(it.key()) || !it->is_object()) continue;
                Mark m;
                const std::string r = StringField(*it, "result");
                if (r == "pass") m.Result = EResult::Pass;
                else if (r == "fail") m.Result = EResult::Fail;
                else if (r == "skip") m.Result = EResult::Skip;
                m.Note  = CleanNote(StringField(*it, "note"));
                m.Build = CleanBuild(StringField(*it, "build"));
                m.Hash  = StringField(*it, "hash");
                if (!ValidHash(m.Hash)) m.Hash.clear();
                if (m.Result == EResult::None && m.Note.empty()) continue;
                aOut.Checks[it.key()] = m;
            }
        const auto shots = j.find("shots");
        if (shots != j.end() && shots->is_object())
            for (auto it = shots->begin(); it != shots->end(); ++it)
            {
                if (!ValidFileName(it.key()) || !it->is_object()) continue;
                ShotMark m;
                m.Taken = BoolField(*it, "taken");
                m.Build = CleanBuild(StringField(*it, "build"));
                m.Hash  = StringField(*it, "hash");
                if (!ValidHash(m.Hash)) m.Hash.clear();
                if (m.Taken) aOut.Shots[it.key()] = m;
            }
        return true;
    }

    std::string ResultsJson(const Results& aResults)
    {
        nlohmann::json j = nlohmann::json::object();
        j["format"] = kFormat;
        nlohmann::json checks = nlohmann::json::object();
        for (const auto& [id, m] : aResults.Checks)
        {
            if (m.Result == EResult::None && m.Note.empty()) continue;
            checks[id] = {{"result", ResultName(m.Result)}, {"note", m.Note}, {"build", m.Build}, {"hash", m.Hash}};
        }
        j["checks"] = checks;
        nlohmann::json shots = nlohmann::json::object();
        for (const auto& [file, m] : aResults.Shots)
            if (m.Taken) shots[file] = {{"taken", true}, {"build", m.Build}, {"hash", m.Hash}};
        j["shots"] = shots;
        // Invalid UTF-8 in a note is replaced, never thrown on.
        return j.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n";
    }

    bool Stale(const Mark& aMark, const Check& aCheck)
    {
        return aMark.Result != EResult::None && aMark.Hash != aCheck.Hash;
    }

    bool Stale(const ShotMark& aMark, const Shot& aShot)
    {
        return aMark.Taken && aMark.Hash != aShot.Hash;
    }

    bool Done(const Results& aResults, const Check& aCheck)
    {
        const auto m = aResults.Checks.find(aCheck.Id);
        return m != aResults.Checks.end() && m->second.Result != EResult::None && !Stale(m->second, aCheck);
    }

    bool Passed(const Results& aResults, const Check& aCheck)
    {
        const auto m = aResults.Checks.find(aCheck.Id);
        return m != aResults.Checks.end() && m->second.Result == EResult::Pass && !Stale(m->second, aCheck);
    }

    std::string Report(const Tests& aTests, const Results& aResults, const std::string& aBuild,
                       const std::string& aNexus, const std::string& aLanguages, const std::string& aSystem)
    {
        std::map<std::string, const Check*> byId;
        for (const Session& s : aTests.Sessions)
            for (const Check& c : s.Checks) byId[c.Id] = &c;

        std::string out;
        for (const std::string& line : aTests.Template)
        {
            std::string filled;
            std::vector<std::string> notes;
            for (size_t i = 0; i < line.size();)
            {
                const bool startOk = i == 0 || !std::isalnum(static_cast<unsigned char>(line[i - 1]));
                const size_t len = startOk ? IdAt(line, i) : 0;
                const bool endOk = len > 0 && (i + len == line.size() || !std::isalnum(static_cast<unsigned char>(line[i + len])));
                if (!endOk)
                {
                    filled += line[i++];
                    continue;
                }
                const std::string id = line.substr(i, len);
                filled += id;
                i += len;
                const auto c = byId.find(id);
                const auto m = aResults.Checks.find(id);
                if (c == byId.end() || m == aResults.Checks.end()) continue;
                if (Stale(m->second, *c->second)) filled += " changed";
                else if (m->second.Result == EResult::Pass) filled += " ok";
                else if (m->second.Result == EResult::Fail) filled += " FAIL";
                else if (m->second.Result == EResult::Skip) filled += " skip";
                if (!m->second.Note.empty()) notes.push_back(id + ": " + m->second.Note);
            }
            if (StartsWith(filled, "Build:"))
            {
                const auto fill = [&filled](const std::string& aPlaceholder, const std::string& aValue) {
                    const size_t p = filled.find(aPlaceholder);
                    if (p != std::string::npos && !aValue.empty()) filled.replace(p, aPlaceholder.size(), aValue);
                };
                fill("(stamp from the log)", aBuild);
                fill("(Nexus version)", aNexus);
                fill("(languages)", aLanguages);
                fill("(system)", aSystem);
            }
            for (const std::string& n : notes) filled += "  [" + n + "]";
            out += filled + "\r\n";
        }
        return out;
    }

    std::string ShotsReport(const std::vector<ShotGroup>& aGroups, const Results& aResults, const std::string& aBuild)
    {
        std::string out = "Screenshots taken (build " + aBuild + "):\r\n";
        size_t n = 0;
        for (const ShotGroup& g : aGroups)
            for (const Shot& s : g.Shots)
            {
                const auto m = aResults.Shots.find(s.File);
                if (m == aResults.Shots.end() || !m->second.Taken) continue;
                out += "- #" + std::to_string(s.Number) + " " + s.File + (Stale(m->second, s) ? " (its row changed since)" : "") + "\r\n";
                n++;
            }
        if (n == 0) out += "(none yet)\r\n";
        return out;
    }

    std::string ReportFile(const Tests& aTests, const std::vector<ShotGroup>& aGroups, const Results& aResults,
                           const std::string& aBuild, const std::string& aWritten,
                           const std::string& aNexus, const std::string& aLanguages, const std::string& aSystem)
    {
        // English, like the report it wraps: it's pasted into a message, not shown in game.
        return "In-game test marks, written " + aWritten + " (a copy: the addon reads checklist.json).\r\n\r\n" +
               Report(aTests, aResults, aBuild, aNexus, aLanguages, aSystem) + "\r\n" + ShotsReport(aGroups, aResults, aBuild);
    }
}

#endif
