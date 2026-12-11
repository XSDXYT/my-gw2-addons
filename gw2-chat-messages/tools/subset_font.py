# SPDX-License-Identifier: LGPL-3.0-only
"""Regenerate the embedded Chat Messages CJK font from Noto Sans SC."""
import argparse
import json
from pathlib import Path

from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

ROOT = Path(__file__).resolve().parent.parent
FONT_DIR = ROOT / "resources/fonts"

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("noto_font", type=Path, help="Original Noto Sans SC variable TrueType font")
    args = parser.parse_args()

    locale = json.loads((ROOT / "localization/cn.json").read_text(encoding="utf-8"))
    text = "".join(locale["Texts"].values()) + locale["DisplayName"]
    # Directly rendered addon names and the default printable ASCII range.
    text += "简体中文聊天消息（简体中文版）按文件夹整理聊天宏，并将一行或多行消息发送到所选频道。"
    notes = (ROOT / "CHANGELOG.md").read_text(encoding="utf-8")
    version_heading = f"\n## [{locale['AddonVersion']}]"
    text += notes.partition(version_heading)[2].partition("\n## [")[0]
    charset = sorted({ord(c) for c in text if ord(c) >= 0x100} | set(range(0x20, 0x7F)))
    font = instantiateVariableFont(TTFont(args.noto_font), {"wght": 400})
    subsetter = subset.Subsetter()
    subsetter.populate(unicodes=charset)
    subsetter.subset(font)
    missing = set(charset) - font.getBestCmap().keys()
    if missing:
        raise ValueError("Missing font code points: " + ", ".join(f"U+{c:04X}" for c in sorted(missing)))

    names = {
        1: "Chat Messages CJK", 2: "Regular", 3: "ChatMessagesCJK-Regular",
        4: "Chat Messages CJK Regular", 6: "ChatMessagesCJK-Regular", 16: "Chat Messages CJK",
        17: "Regular", 18: "Chat Messages CJK Regular", 21: "Chat Messages CJK", 22: "Regular",
    }
    for record in font["name"].names:
        if record.nameID in names:
            record.string = names[record.nameID].encode(record.getEncoding())
    font.save(FONT_DIR / "ChatMessagesCJK.ttf")
    (FONT_DIR / "zh-glyphs.txt").write_text("".join(map(chr, charset)), encoding="utf-8")
    print(f"Checked {len(charset)} glyphs in Chat Messages CJK.")

if __name__ == "__main__":
    main()
