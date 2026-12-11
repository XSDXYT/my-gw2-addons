# 聊天消息（简体中文版）

《激战2》的 Nexus 聊天宏插件。安装后默认显示简体中文。可在插件设置里切换语言。

## 来源与授权

- 原作者为 [Marthisdil](https://github.com/Marthisdil)。
- 基于 [GW2 Chat Messages 2026.12.09.1951](https://github.com/Marthisdil/GW2_Chat_Messages/releases/tag/2026.12.09.1951)，对应上游提交 [b07d110e380f9c9d920a93d7985503d689fdb2c9](https://github.com/Marthisdil/GW2_Chat_Messages/commit/b07d110e380f9c9d920a93d7985503d689fdb2c9)。
- 本目录提供发布 DLL 对应的源码、构建脚本和资源，按 [LGPL-3.0-only](COPYING.LESSER) 发布。保留原作者的版权声明和 [GPLv3 正文](COPYING)。各构建依赖和内置字体保留各自的许可证，见 [依赖来源](vendor/README.md) 和 [字体授权](resources/fonts/OFL.txt)。

## 安装与更新

1. 下载 [Windows x64 DLL](https://xsdxyt.github.io/my-gw2-addons/gw2-chat-messages/GW2_Chat_Messages_zh_CN.dll)，放入已安装 Nexus 的游戏目录下的 `addons\`，启动游戏后在 Nexus 启用「聊天消息（简体中文版）」。
2. 此汉化版的固定 Nexus Signature 为 `0x13428DCF`，通过 `UP_Direct` 更新。Nexus 比对同名 [`.dll.md5`](https://xsdxyt.github.io/my-gw2-addons/gw2-chat-messages/GW2_Chat_Messages_zh_CN.dll.md5) 与本机 DLL 的哈希。
3. 汉化版的数据位于 `addons\GW2_Chat_Messages_zh_CN\`。如需沿用原版宏库，关闭游戏后可从 `addons\GW2_Chat_Messages\` 复制 `macros.json`。

## 本次改动（2026-12-11）

- 简中覆盖主界面、快捷菜单、宏编辑器、设置、首次运行导览、导入导出、回收站、备份、游戏按键、发送记录、校验和错误提示。
- 沿用上游的语言格式、配置键和宏处理逻辑。副本使用独立的 Nexus 按键标识和数据目录。游戏 API 的动态地图名、用户输入以及上游历史更新说明沿用原有数据来源。
- 插件自有窗口通过 Nexus 注册内置的简中字体。Nexus 自身的插件列表、提示与其他窗口使用 Nexus 所选字体。

## 构建

在 Windows 上装好 Visual Studio 2022 的 C++ 桌面工具和 Windows SDK。用开发者命令提示符进入本目录，执行：

```powershell
msbuild GW2_Chat_Messages.sln /m /p:Configuration=Release /p:Platform=x64 /p:ChatMsgNoPerfRecorder=true
```

也可以在 Linux 上安装 [LLVM-MinGW UCRT](https://github.com/mstorsjo/llvm-mingw/releases) 并使用 Python 3 交叉编译。首次发布使用 LLVM-MinGW `20261202`。

```bash
python3 tools/build_cross.py --toolchain /path/to/llvm-mingw --jobs 3
```

构建结果为 `build/Release/GW2_Chat_Messages_zh_CN.dll`。可将修改后的 DLL 放回 `addons\` 目录覆盖本地汉化版。调试本地修改时，可在 Nexus 中关闭该插件的自动更新。

更新文案并引入新字形时，用 Python 的 `fonttools` 和上游 Noto Sans SC 可变字体运行 `tools/subset_font.py` 重新生成字体及字形表。发布时只替换 GitHub Pages 源目录 `docs/gw2-chat-messages/` 下的 DLL 及其 MD5。MD5 文件使用 32 位小写十六进制字符。
