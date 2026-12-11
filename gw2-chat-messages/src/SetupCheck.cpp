// SPDX-License-Identifier: LGPL-3.0-only
#include "SetupCheck.h"

#include "Hotkey.h"
#include "Localization.h"

namespace SetupCheck
{
    namespace
    {
        using Localization::Fmt;

        void CountIn(const MacroTree::Node& aNode, size_t& aCount)
        {
            if (aNode.IsMacro())
            {
                for (const MacroTree::Line& l : aNode.Lines)
                    if (l.Channel == MacroTree::EChannel::Squad && l.SquadBroadcast)
                    {
                        aCount++;
                        break;
                    }
                return;
            }
            for (const auto& child : aNode.Children) CountIn(*child, aCount);
        }

        void HotkeysIn(const MacroTree::Node& aNode, std::vector<const MacroTree::Node*>& aOut)
        {
            if (aNode.IsMacro())
            {
                if (Hotkey::Fires(aNode.Hotkey) && !Hotkey::IsMouseKey(aNode.Hotkey.Key)) aOut.push_back(&aNode);
                return;
            }
            for (const auto& child : aNode.Children) HotkeysIn(*child, aOut);
        }

        int Rank(EState aState)
        {
            switch (aState)
            {
            case EState::Problem: return 3;
            case EState::Warn:    return 2;
            case EState::Later:   return 1;
            default:              return 0;
            }
        }
    }

    std::vector<Item> Build(const Facts& f)
    {
        std::vector<Item> items;

        // The Chat key: without it nothing can be sent.
        if (f.ChatBound) items.push_back({EState::Ok, TR("Chat key: set in Nexus"), {}});
        else
            items.push_back({EState::Problem, TR("Chat key: not set in Nexus"),
                             TR("Set \"Chat\" in Nexus > Options > Game Keybinds to the key you open chat with in the "
                                "game. The addon opens chat with it; without it, no macro can be sent.")});

        // The Squad Broadcast key: only for squad broadcast lines.
        if (f.SquadBound) items.push_back({EState::Ok, TR("Squad Broadcast key: set in Nexus"), {}});
        else if (f.BroadcastMacros > 0)
            items.push_back({EState::Warn, TR("Squad Broadcast key: not set in Nexus"),
                             Fmt(TR("%zu macro(s) send a squad broadcast, and they can't be sent without it. Set "
                                    "\"Squad Broadcast\" in Nexus > Options > Game Keybinds."), f.BroadcastMacros)});
        else
            items.push_back({EState::Ok, TR("Squad Broadcast key: not set in Nexus"),
                             TR("Only needed for squad broadcast lines, and none of your macros has one.")});

        // Game data (MumbleLink): where the player is, and whether chat is open.
        if (!f.MumblePresent)
            items.push_back({EState::Problem, TR("Game data (MumbleLink): not available"),
                             TR("Nexus doesn't share the game's MumbleLink data, which the addon needs to know when "
                                "it can type. Restart the game; if it stays like this, report it.")});
        else if (!f.InGameplay)
            items.push_back({EState::Later, TR("Game data (MumbleLink): check again in game"),
                             TR("On a loading screen or at character select. Load a character, then click Check now "
                                "again.")});
        else if (!f.MumbleTicking)
            items.push_back({EState::Problem, TR("Game data (MumbleLink): not updating"),
                             TR("The game's MumbleLink data isn't changing. Another program may be using it, or the "
                                "game was started with -mumble and another name.")});
        else if (f.MapName.empty())
            items.push_back({EState::Ok, TR("Game data (MumbleLink): working"), {}});
        else
            items.push_back({EState::Ok, TR("Game data (MumbleLink): working"),
                             Fmt(TR("You're in %s."), f.MapName.c_str())});

        // The addon folder: macros, settings and backups are saved there.
        switch (f.FolderWritable)
        {
        case EKnown::Yes:
            items.push_back({EState::Ok, TR("Addon folder: can be written"), {}});
            break;
        case EKnown::No:
            items.push_back({EState::Problem, TR("Addon folder: can't be written"),
                             Fmt(TR("%s Your macros and settings can't be saved. Check that the folder isn't "
                                    "read-only and that the drive has free space."),
                                 f.FolderError.empty() ? "" : (f.FolderError + ".").c_str())});
            break;
        default:
            items.push_back({EState::Later, TR("Addon folder: checking..."), {}});
            break;
        }

        // The library file.
        if (f.LibraryFromNewer)
            items.push_back({EState::Warn, TR("Your library: read-only"),
                             TR("macros.json was saved by a newer version of the addon, so this version doesn't save "
                                "over it. Update the addon to change your macros.")});
        else if (f.LastSaveFailed)
            items.push_back({EState::Problem, TR("Your library: the last save failed"),
                             TR("The Nexus log says why (filter it by \"Chat Messages\"). See the addon folder above.")});
        else
            items.push_back({EState::Ok, TR("Your library: saved"), {}});

        // Every macro hotkey against every other key (docs/design.md, "Game keys"): another
        // program's Windows shortcut, a Nexus keybind, a game key, another macro. The ones that
        // never fire first.
        {
            std::vector<std::string> never, both;
            for (const std::string& t : f.HotkeysTaken)
                never.push_back(Fmt(TR("%s: another program's Windows shortcut"), t.c_str()));
            for (const Facts::Clash& c : f.HotkeyClashes) (c.Never ? never : both).push_back(c.Text);
            const size_t n = never.size() + both.size();
            if (n > 0)
            {
                std::string list;
                for (const auto* group : {&never, &both})
                    for (const std::string& t : *group) list += (list.empty() ? "" : "; ") + t;
                items.push_back({EState::Warn, Fmt(TR("Hotkeys: %zu clash(es)"), n),
                                 Fmt(TR("%s. A key that another program or a Nexus keybind keeps never reaches the "
                                        "addon, and a hotkey shared by macros active in the same place sends "
                                        "nothing. A game key, or a Nexus keybind that lets the key through, does "
                                        "both. Give the macro another hotkey, or change the other key."),
                                     list.c_str())});
            }
            else if (f.HotkeysUnknown > 0)
                items.push_back({EState::Later, TR("Hotkeys: checking..."), {}});
            else if (f.HotkeysChecked > 0)
                items.push_back({EState::Ok, TR("Hotkeys: no clashes"), {}});
        }

        // Where the game keys in those warnings come from.
        if (f.GameKeysListed)
        {
            std::string problems;
            for (const std::string& p : f.GameKeysProblems) problems += (problems.empty() ? "" : " ") + p;
            const char* steps = TR("To update them, save your bindings in the game: Options > Control Options > "
                                   "Save Bindings, then Read them again in the settings (General tab, Game keys).");
            std::string detail;
            EState state = EState::Ok;
            std::string title;
            if (f.GameKeysFrom == 0)
            {
                state  = EState::Warn;
                title  = TR("Game keys: only GW2's defaults known");
                detail = Fmt(TR("Hotkey warnings use GW2's default keys, which may not be yours. %s"), steps);
            }
            else
            {
                title = Fmt(f.GameKeysFrom == 2 ? TR("Game keys: from your saved bindings (%s)") : TR("Game keys: from Nexus (%s)"),
                            f.GameKeysDate.c_str());
                if (f.GameKeysOld)
                {
                    state  = EState::Warn;
                    detail = Fmt(TR("Over 30 days old: if you've changed keys since, the warnings may be wrong. %s"), steps);
                }
            }
            if (!problems.empty())
            {
                state  = EState::Warn;
                detail = detail.empty() ? problems : detail + " " + problems;
            }
            items.push_back({state, title, detail});
        }

        // Linked macros while Advanced options is off.
        if (f.LinkedBlocked > 0)
            items.push_back({EState::Warn, TR("Advanced options: off"),
                             Fmt(TR("%zu macro(s) linked to a text file can't be sent while it's off."), f.LinkedBlocked)});

        // The map list (filters' map search and {map}).
        if (f.MapsListed > 0)
            items.push_back({EState::Ok, Fmt(TR("Map list: %zu maps"), f.MapsListed), {}});
        else if (!f.MapListError.empty())
            items.push_back({EState::Warn, TR("Map list: not loaded"),
                             Fmt(TR("The last try failed: %s. Map names show as numbers until it loads."),
                                 f.MapListError.c_str())});
        else
            items.push_back({EState::Warn, TR("Map list: not loaded"),
                             TR("It's fetched from the GW2 API. Map names show as numbers until it loads.")});

        return items;
    }

    EState Worst(const std::vector<Item>& aItems)
    {
        EState worst = EState::Ok;
        for (const Item& i : aItems)
            if (Rank(i.State) > Rank(worst)) worst = i.State;
        return worst;
    }

    const char* StateWord(EState aState)
    {
        switch (aState)
        {
        case EState::Warn:    return TR("Note");
        case EState::Problem: return TR("Problem");
        case EState::Later:   return TR("Later");
        default:              return TR("OK");
        }
    }

    std::string ToText(const std::vector<Item>& aItems)
    {
        std::string out;
        for (const Item& i : aItems)
        {
            out += StateWord(i.State);
            out += ": ";
            out += i.Title;
            if (!i.Detail.empty())
            {
                out += " - ";
                out += i.Detail;
            }
            out += "\r\n";
        }
        return out;
    }

    std::vector<const MacroTree::Node*> KeyboardHotkeyMacros(const MacroTree::Tree& aTree)
    {
        std::vector<const MacroTree::Node*> out;
        HotkeysIn(aTree.Root(), out);
        return out;
    }

    size_t CountBroadcastMacros(const MacroTree::Tree& aTree)
    {
        size_t n = 0;
        CountIn(aTree.Root(), n);
        return n;
    }
}
