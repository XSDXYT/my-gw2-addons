// SPDX-License-Identifier: LGPL-3.0-only
// Standalone tests for src/Search.cpp (the library's search box).

#include <string>

#include "MacroTree.h"
#include "Search.h"
#include "TestCheck.h"

using namespace MacroTree;

static void TestFold()
{
    CHECK(Search::Fold("Hello World") == "hello world");
    CHECK(Search::Fold("Caf\xC3\xA9") == "cafe");                 // Café
    CHECK(Search::Fold("\xC3\x84rger") == "arger");               // Ärger
    CHECK(Search::Fold("Stra\xC3\x9F" "e") == "strasse");         // Straße
    CHECK(Search::Fold("\xC5\x92uvre") == "oeuvre");              // Œuvre
    CHECK(Search::Fold("\xC3\x97") == "\xC3\x97");                // × kept
    CHECK(Search::Fold("\xE2\x9C\x93 ok") == "\xE2\x9C\x93 ok");  // ✓ kept
    std::vector<size_t> map;
    CHECK(Search::Fold("a\xC3\xA9z", &map) == "aez");
    CHECK(map.size() == 3 && map[0] == 0 && map[1] == 1 && map[2] == 3);
    CHECK(Search::Trim("  x y \t") == "x y");
}

static void TestFindRange()
{
    size_t at = 0, len = 0;
    CHECK(Search::FindRange("Gorseval", "SEV", at, len) && at == 3 && len == 3);
    // "cafe" in "Le Café bleu": the range covers the 2-byte é.
    CHECK(Search::FindRange("Le Caf\xC3\xA9 bleu", "cafe", at, len) && at == 3 && len == 5);
    CHECK(Search::FindRange("Le Caf\xC3\xA9 bleu", "  CAF\xC3\x89 ", at, len) && at == 3 && len == 5);
    CHECK(!Search::FindRange("Gorseval", "xyz", at, len));
    CHECK(!Search::FindRange("Gorseval", "   ", at, len));
    // Ends inside "ss" from ß: the whole ß is taken.
    CHECK(Search::FindRange("Stra\xC3\x9F" "e", "stras", at, len) && at == 0 && len == 6);
}

static void TestRun()
{
    Tree t;
    Node* raids = t.AddFolder(nullptr, "Raids").Target;
    Node* w3    = t.AddFolder(raids, "Wing 3").Target;
    Node* gors  = t.AddMacro(w3, "Gorseval").Target;
    Node* sab   = t.AddMacro(w3, "Sabetha").Target;
    Node* wvw   = t.AddFolder(nullptr, "WvW").Target;
    Node* tag   = t.AddMacro(wvw, "Tag up").Target;
    Node* empty = t.AddFolder(nullptr, "Empty").Target;
    gors->Lines.push_back({EChannel::Squad, "Stack on the egg", "", false});
    sab->Lines.push_back({EChannel::Whisper, "hi", "Some Friend", false});
    tag->Hotkey.Key = 0x70; // F1
    tag->Hotkey.Ctrl = true;

    // Empty query: inactive, everything shows.
    Search::Result r;
    Search::Run(t.Root(), "   ", r);
    CHECK(!r.Active);
    CHECK(r.Shows(gors->Id) && r.Shows(empty->Id));

    // A macro's name: it and the folders above it show; the folders open.
    Search::Run(t.Root(), "gorse", r);
    CHECK(r.Active && r.MacroMatches == 1 && r.FolderMatches == 0);
    CHECK(r.Matches.count(gors->Id) == 1);
    CHECK(r.Shows(gors->Id) && r.Shows(w3->Id) && r.Shows(raids->Id));
    CHECK(r.ForcedOpen(raids->Id) && r.ForcedOpen(w3->Id));
    CHECK(!r.Shows(sab->Id) && !r.Shows(wvw->Id) && !r.Shows(tag->Id) && !r.Shows(empty->Id));

    // Line text, whisper recipient and hotkey.
    Search::Run(t.Root(), "EGG", r);
    CHECK(r.Matches.count(gors->Id) == 1);
    Search::Run(t.Root(), "friend", r);
    CHECK(r.Matches.count(sab->Id) == 1 && r.MacroMatches == 1); // and the last search was cleared
    Search::Run(t.Root(), "ctrl+f1", r);
    CHECK(r.Matches.count(tag->Id) == 1 && r.MacroMatches == 1 && r.ForcedOpen(wvw->Id));

    // A folder's name: it and everything inside show; it isn't forced open.
    Search::Run(t.Root(), "wing", r);
    CHECK(r.FolderMatches == 1 && r.MacroMatches == 0);
    CHECK(r.Matches.count(w3->Id) == 1);
    CHECK(r.Shows(gors->Id) && r.Shows(sab->Id) && r.Inside.count(sab->Id) == 1);
    CHECK(r.ForcedOpen(raids->Id) && !r.ForcedOpen(w3->Id));

    // Nothing matches.
    Search::Run(t.Root(), "zzz", r);
    CHECK(r.Active && r.Matches.empty() && !r.Shows(raids->Id));

    // A folder never matches on its contents' text, only its name.
    CHECK(!Search::NodeMatches(*w3, "egg"));
}

// "Only active here": the filter alone, and together with search text.
static void TestActiveOnly()
{
    Tree t;
    Node* raids = t.AddFolder(nullptr, "Raids").Target;
    Node* w3    = t.AddFolder(raids, "Wing 3").Target;
    Node* gors  = t.AddMacro(w3, "Gorseval").Target; // PvE only
    Node* sab   = t.AddMacro(w3, "Sabetha").Target;  // everywhere
    Node* wvw   = t.AddFolder(nullptr, "WvW").Target;
    Node* tag   = t.AddMacro(wvw, "Tag up").Target;  // WvW, map 38 only
    Node* empty = t.AddFolder(nullptr, "Empty").Target;
    gors->GameModes = GM_PvE;
    tag->GameModes  = GM_WvW;
    tag->MapIds     = {38};

    Search::Where wvw38;
    wvw38.ActiveOnly = true;
    wvw38.Mode       = GM_WvW;
    wvw38.MapId      = 38;

    // The filter alone: only active macros, with their folders opened.
    Search::Result r;
    Search::Run(t.Root(), "", wvw38, r);
    CHECK(r.Active && r.Matches.empty() && r.ShownMacros == 2);
    CHECK(r.Shows(sab->Id) && r.Shows(tag->Id) && !r.Shows(gors->Id));
    CHECK(r.Shows(raids->Id) && r.Shows(w3->Id) && r.Shows(wvw->Id) && !r.Shows(empty->Id));
    CHECK(r.ForcedOpen(raids->Id) && r.ForcedOpen(w3->Id) && r.ForcedOpen(wvw->Id));

    // Another map in WvW: "Tag up" (map 38 only) isn't active.
    Search::Where wvw95 = wvw38;
    wvw95.MapId = 95;
    Search::Run(t.Root(), "   ", wvw95, r);
    CHECK(r.ShownMacros == 1 && !r.Shows(tag->Id) && !r.Shows(wvw->Id));

    // With text: a matched folder shows only its active macros, and is opened.
    Search::Run(t.Root(), "wing", wvw38, r);
    CHECK(r.FolderMatches == 1 && r.Matches.count(w3->Id) == 1);
    CHECK(r.Shows(sab->Id) && !r.Shows(gors->Id) && r.ShownMacros == 1);
    CHECK(r.ForcedOpen(w3->Id) && r.ForcedOpen(raids->Id));
    CHECK(!r.Shows(tag->Id));

    // A matching macro that isn't active here isn't shown.
    Search::Where pve = wvw38;
    pve.Mode = GM_PvE;
    pve.MapId = 15;
    Search::Run(t.Root(), "tag", pve, r);
    CHECK(r.Active && r.Visible.empty() && r.MacroMatches == 0);
    Search::Run(t.Root(), "gorse", pve, r);
    CHECK(r.MacroMatches == 1 && r.Shows(gors->Id) && r.Shows(raids->Id));

    // No game mode (character select, loading): only macros active everywhere.
    Search::Where none;
    none.ActiveOnly = true;
    Search::Run(t.Root(), "", none, r);
    CHECK(r.ShownMacros == 1 && r.Shows(sab->Id));

    // Filter off and no text: inactive, the whole tree.
    Search::Run(t.Root(), "", Search::Where{}, r);
    CHECK(!r.Active && r.Shows(gors->Id) && r.Shows(empty->Id));
}

// A note is searched too (folded like the rest).
static void TestNoteSearch()
{
    Tree t;
    Node* m = t.AddMacro(nullptr, "Pull").Target;
    m->Note = "Für den Kommandeur";
    CHECK(Search::NodeMatches(*m, Search::Fold("kommandeur")));
    CHECK(Search::NodeMatches(*m, Search::Fold("fur den")));
    CHECK(!Search::NodeMatches(*m, Search::Fold("raid")));
    Node* f = t.AddFolder(nullptr, "Folder").Target;
    f->Note = "kommandeur"; // folders don't have notes: never matched by one
    CHECK(!Search::NodeMatches(*f, Search::Fold("kommandeur")));
}

// FoldCache: the same results as without it, and a node is folded again only when one of its
// texts changed; deleted nodes are forgotten at the next search.
static void TestFoldCache()
{
    Tree t;
    Node* raids = t.AddFolder(nullptr, "Raids").Target;
    Node* gors  = t.AddMacro(raids, "Gorseval").Target;
    gors->Lines.push_back(Line{EChannel::Squad, "Break bar now", "", false, "", nullptr});
    gors->Lines.push_back(Line{EChannel::Whisper, "hi", "D\xC3\xBCrer", false, "", nullptr}); // Dürer
    gors->Note = "f\xC3\xBCr den Boss";                                                      // für
    gors->Hotkey.Key  = 0x70; // F1
    gors->Hotkey.Ctrl = true;
    Node* cafe = t.AddFolder(nullptr, "Caf\xC3\xA9").Target;
    Node* tea  = t.AddMacro(cafe, "Tea time").Target;
    tea->Lines.push_back(Line{EChannel::Say, "Bar is open", "", false, "", nullptr});

    Search::FoldCache cache;
    for (const char* q : {"gors", "break", "durer", "fur", "ctrl+f1", "cafe", "bar", "zz", "time"})
    {
        Search::Result plain, cached;
        Search::Run(t.Root(), q, Search::Where{}, plain);
        Search::Run(t.Root(), q, Search::Where{}, cached, &cache);
        CHECK(plain.Matches == cached.Matches);
        CHECK(plain.Visible == cached.Visible);
        CHECK(plain.Open == cached.Open);
    }
    CHECK(cache.Size() == 4);
    CHECK(cache.Folds() == 4); // each node folded once over all those searches

    Search::Result r;
    tea->Lines[0].Message = "Kitchen closed"; // an edit: only that macro is folded again
    Search::Run(t.Root(), "kitchen", Search::Where{}, r, &cache);
    CHECK(cache.Folds() == 5);
    CHECK(r.Matches.count(tea->Id) == 1);
    Search::Run(t.Root(), "bar", Search::Where{}, r, &cache);
    CHECK(r.Matches.count(tea->Id) == 0 && r.Matches.count(gors->Id) == 1);
    CHECK(cache.Folds() == 5);

    gors->Hotkey = Hotkey::Combo{}; // the hotkey removed: no longer found by it
    Search::Run(t.Root(), "ctrl+f1", Search::Where{}, r, &cache);
    CHECK(r.Matches.empty());
    CHECK(cache.Folds() == 6);

    const uint64_t teaId = tea->Id;
    CHECK(t.Delete(*tea).Ok);
    Search::Run(t.Root(), "cafe", Search::Where{}, r, &cache);
    CHECK(cache.Size() == 3); // the deleted macro is forgotten
    CHECK(r.Matches.count(cafe->Id) == 1 && r.Visible.count(teaId) == 0);

    // A search without text doesn't look at the nodes, so it forgets nothing.
    Search::Run(t.Root(), "", Search::Where{}, r, &cache);
    CHECK(cache.Size() == 3);

    // The fingerprint: the same texts give the same one, any change (even an empty text added) a new one.
    const uint64_t before = Search::FoldCache::Fingerprint(*gors);
    CHECK(Search::FoldCache::Fingerprint(*gors) == before);
    gors->Lines.push_back(Line{EChannel::Say, "", "", false, "", nullptr});
    CHECK(Search::FoldCache::Fingerprint(*gors) != before);
    gors->Lines.pop_back();
    CHECK(Search::FoldCache::Fingerprint(*gors) == before);
    gors->Name = "Gorsevak";
    CHECK(Search::FoldCache::Fingerprint(*gors) != before);
    gors->Name = "Gorseval";
}

// Warm: folds a node ahead of a search, once; the search then folds nothing more and finds the
// same as without the cache. An edit after warming is still noticed.
static void TestFoldCacheWarm()
{
    Tree t;
    Node* raids = t.AddFolder(nullptr, "Raids").Target;
    Node* gors  = t.AddMacro(raids, "Gorseval").Target;
    gors->Lines.push_back(Line{EChannel::Squad, "Break bar now", "", false, "", nullptr});
    Node* tea = t.AddMacro(nullptr, "Tea time").Target;
    tea->Lines.push_back(Line{EChannel::Say, "Bar is open", "", false, "", nullptr});

    Search::FoldCache cache;
    cache.SetGen(1);
    CHECK(cache.Warm(*raids));
    CHECK(cache.Warm(*gors));
    CHECK(cache.Warm(*tea));
    CHECK(!cache.Warm(*gors)); // already there
    CHECK(cache.Folds() == 3);

    Search::Result plain, cached;
    Search::Run(t.Root(), "bar", Search::Where{}, plain);
    cache.SetGen(1);
    Search::Run(t.Root(), "bar", Search::Where{}, cached, &cache);
    CHECK(plain.Matches == cached.Matches);
    CHECK(cached.Matches.count(gors->Id) == 1 && cached.Matches.count(tea->Id) == 1);
    CHECK(cache.Folds() == 3); // the search folded nothing: all were warm
    CHECK(cache.Size() == 3);  // and the warmed entries were kept by its Prune

    tea->Lines[0].Message = "Kitchen closed"; // an edit, in a new generation: folded again
    cache.SetGen(2);
    Search::Run(t.Root(), "kitchen", Search::Where{}, cached, &cache);
    CHECK(cached.Matches.count(tea->Id) == 1);
    CHECK(cache.Folds() == 4);
}

// With the library's generation set, a change it was told about is found at once, and one it
// wasn't (a missed MarkDirty) within kCheckEvery runs.
static void TestFoldCacheGen()
{
    Tree t;
    Node* f = t.AddFolder(nullptr, "Folder").Target;
    std::vector<Node*> macros;
    for (int i = 0; i < 20; i++)
    {
        Node* m = t.AddMacro(f, "Macro " + std::to_string(i)).Target;
        m->Lines.push_back(Line{EChannel::Say, "hello", "", false, "", nullptr});
        macros.push_back(m);
    }
    Search::FoldCache cache;
    Search::Result r;
    uint64_t gen = 1;
    cache.SetGen(gen);
    Search::Run(t.Root(), "hello", Search::Where{}, r, &cache);
    CHECK(r.Matches.size() == 20);
    const size_t folds = cache.Folds();
    for (int i = 0; i < 10; i++) Search::Run(t.Root(), "hello", Search::Where{}, r, &cache);
    CHECK(cache.Folds() == folds); // nothing changed: nothing folded again

    // A change with a new generation: found on the next run.
    macros[3]->Lines[0].Message = "goodbye";
    cache.SetGen(++gen);
    Search::Run(t.Root(), "hello", Search::Where{}, r, &cache);
    CHECK(r.Matches.size() == 19 && r.Matches.count(macros[3]->Id) == 0);

    // Changes without a new generation: every one found within kCheckEvery runs.
    for (Node* m : macros) m->Lines[0].Message = "changed";
    size_t runs = 0;
    do
    {
        Search::Run(t.Root(), "hello", Search::Where{}, r, &cache);
        runs++;
    } while (!r.Matches.empty() && runs < 100);
    CHECK(r.Matches.empty());
    CHECK(runs <= Search::FoldCache::kCheckEvery);
    CHECK(runs > 1); // not all at once: most nodes were trusted on the first run

    // And they're right: the same as a search without the cache.
    Search::Result plain;
    Search::Run(t.Root(), "changed", Search::Where{}, plain);
    Search::Run(t.Root(), "changed", Search::Where{}, r, &cache);
    CHECK(plain.Matches == r.Matches);
}

void RunSearchTests()
{
    TestFold();
    TestFindRange();
    TestRun();
    TestActiveOnly();
    TestNoteSearch();
    TestFoldCache();
    TestFoldCacheWarm();
    TestFoldCacheGen();
}
