// SPDX-License-Identifier: LGPL-3.0-only
#pragma once

#include <windows.h>

// The macro library window: folder tree (left) and details of the selected item (right).
// Owns the in-memory library and saves it (debounced) after every change.
// All functions run on the render thread.
namespace Ui
{
    constexpr const char* kMainWindowName = u8"聊天消息###chatmsg_zh_library";
    // The settings gear's texture (IDB_GEAR), loaded by AddonLoad; drawn by the library's toolbar.
    constexpr const char* kGearTextureId  = "ICON_CHATMSG_ZH_GEAR";

    void Init(HMODULE aModule);     // loads the library; call in AddonLoad before registering render callbacks
    void  Shutdown(); // saves pending changes; call in AddonUnload after deregistering renders

    void  Render();        // RT_Render
    void  RenderOptions(); // RT_OptionsRender (Nexus' addon options page)

    void  RenderQuickAccessMenu(); // QuickAccess_AddContextMenu callback: the library as nested menus
    void  ToggleQuickMenu();       // opens (at the mouse) or closes the same menu as a pop-up

    void  ToggleMainWindow();
    void  ToggleSettingsWindow(); // our own Settings window: the options page's settings, one click away
    bool* MainWindowOpenFlag(); // for GUI_RegisterCloseOnEscape
}
