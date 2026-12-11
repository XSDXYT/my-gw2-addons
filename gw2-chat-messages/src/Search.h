// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

// The library's search box (docs/design.md, "Search"): which folders and macros match what was
// typed. No Nexus or ImGui dependency, so it can be unit-tested (tests/SearchTests.cpp).
// Matching ignores case and accents ("cafe" finds "Café"). A macro matches on its name, the text
// of its lines, a whisper's recipient, its note, or its hotkey ("ctrl+f1"); a folder on its name.

#include <cstdint>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "MacroTree.h"

namespace Search
{
    // Lower case with accents removed (Latin-1 letters and œ; ß -> "ss"). Other text is kept as
    // is. aMap, if given, gets the byte offset in aText where each byte of the result came from.
    std::string Fold(const std::string& aText, std::vector<size_t>* aMap = nullptr);

    // Where aQuery (trimmed, folded) is in aText, as a byte range of aText, for highlighting.
    bool FindRange(const std::string& aText, const std::string& aQuery, size_t& aStart, size_t& aLen);

    // Whether one node matches an already folded, trimmed, non-empty query.
    bool NodeMatches(const MacroTree::Node& aNode, const std::string& aFoldedQuery);

    // The folded text NodeMatches looks in, kept per node so a search doesn't fold the whole
    // library again (folding is most of a search's time: docs/performance.md). Each use checks
    // the node's texts against the ones it was folded from (a plain compare, much cheaper than a
    // fold), so an edited macro, a renamed folder or a new language's hotkey names are folded
    // again without anyone having to say so. Not thread-safe: one per thread (the UI's is the
    // render thread's).
    class FoldCache
    {
    public:
        // Whether aNode matches, as NodeMatches(aNode, aFoldedQuery).
        bool Matches(const MacroTree::Node& aNode, const std::string& aFoldedQuery);
        // Folds aNode's texts ahead of a search if it has no entry yet, so the first search doesn't
        // fold the whole library in one frame (X6 with b01dbfd: 2.6 ms for 1,065 macros). Ui.cpp
        // warms a few nodes a frame while the library or the quick menu is open. An entry that's
        // already there is left alone (a search checks it as usual). True when it folded.
        bool Warm(const MacroTree::Node& aNode);
        // Forgets the nodes not looked at since the last Prune (deleted, or no longer searched).
        void   Prune();
        size_t Size() const { return m_Entries.size(); }
        size_t Folds() const { return m_Folds; } // how many times a node was folded (for the tests)

        // The library's generation (Ui.cpp's s_TreeGen), before a run. While it's the same as when
        // a node was last checked, a run checks only one node in kCheckEvery (a different share
        // each run) and trusts the rest: reading every text is most of a search's cost. So a
        // change that never bumped the generation (a missed MarkDirty) is still found within
        // kCheckEvery runs (4 s at the library's two runs a second), and a new generation checks
        // every node. Never called (the tests, by default): every node is checked every run.
        void SetGen(uint64_t aGen)
        {
            m_Gen     = aGen;
            m_HaveGen = true;
        }
        static constexpr uint32_t kCheckEvery = 8;

        // A fingerprint of a node's texts (Fingerprint below): what an entry is checked by.
        static uint64_t Fingerprint(const MacroTree::Node& aNode);

    private:
        // Checked by a fingerprint of the texts it was folded from, not a copy of them: the
        // library's search runs twice a second, and in game reading every text twice (the node's
        // and the copy) cost more than the rest of the search.
        struct Entry;
        void Fill(Entry& aEntry, const MacroTree::Node& aNode, uint64_t aPrint);

        struct Entry
        {
            uint64_t    Print  = 0;     // Fingerprint() of the texts it was folded from
            bool        Filled = false; // Folded holds them (a new entry doesn't yet)
            uint64_t    CheckedGen = 0; // the generation it was last checked in (SetGen)
            std::string Folded;         // the texts folded, joined by '\x1f' (a search can't hold it)
            uint32_t    Round = 0;
        };
        std::unordered_map<uint64_t, Entry> m_Entries;
        uint32_t m_Round = 1;
        size_t   m_Folds = 0;
        uint64_t m_Gen     = 0;
        bool     m_HaveGen = false;
    };

    // "Only active here" (the library's checkbox, and always for the quick menu): only macros that
    // are active in this game mode and on this map (MacroTree::IsActive) are shown.
    struct Where
    {
        bool     ActiveOnly = false;
        uint8_t  Mode  = MacroTree::GM_None;
        uint32_t MapId = 0;
    };

    struct Result
    {
        bool Active = false;                    // false: no search text and no filter, show the whole tree
        std::unordered_set<uint64_t> Matches;   // the nodes that match the text (highlighted)
        std::unordered_set<uint64_t> Visible;   // every node shown
        std::unordered_set<uint64_t> Open;      // folders above a match (or, filtering, a shown macro): opened
        std::unordered_set<uint64_t> Inside;    // shown because they're inside a matched folder
        size_t FolderMatches = 0;
        size_t MacroMatches  = 0;
        size_t ShownMacros   = 0;               // macros shown (matches plus, without the filter, those inside matched folders)

        bool Shows(uint64_t aId) const { return !Active || Visible.count(aId); }
        // A folder with a match below it is opened while searching (its own open state is kept).
        bool ForcedOpen(uint64_t aId) const { return Active && Open.count(aId); }
    };

    // Searches the tree under aRoot (the root itself never matches) into aOut, which is cleared
    // first (filled in place: the UI runs it every frame, so its sets keep their memory).
    // The trash bin isn't searched.
    // - Text only: matches, the folders above them, and everything inside a matched folder.
    // - aWhere.ActiveOnly: only macros active there are shown (with the folders above them); with
    //   text too, an active macro shows when it matches or sits in a matched folder.
    // aCache (optional) keeps the folded texts between runs; a run with text prunes it.
    void Run(const MacroTree::Node& aRoot, const std::string& aQuery, const Where& aWhere, Result& aOut,
             FoldCache* aCache = nullptr);
    void Run(const MacroTree::Node& aRoot, const std::string& aQuery, Result& aOut); // no filter

    std::string Trim(const std::string& aText);
}
