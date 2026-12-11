# SPDX-License-Identifier: LGPL-3.0-only
"""Build the Windows x64 Release DLL with LLVM-MinGW on Linux."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
from pathlib import Path
import subprocess
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parent.parent

def run(command, cwd=ROOT):
    subprocess.run(command, cwd=cwd, check=True)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--toolchain", type=Path, required=True, help="LLVM-MinGW installation directory")
    parser.add_argument("--jobs", type=int, default=2)
    args = parser.parse_args()

    compiler = args.toolchain.resolve() / "bin/x86_64-w64-mingw32-clang++"
    windres = compiler.with_name("x86_64-w64-mingw32-windres")
    output = ROOT / "build/Release"
    intermediate = ROOT / "build/obj/cross-release"
    intermediate.mkdir(parents=True, exist_ok=True)
    output.mkdir(parents=True, exist_ok=True)

    revision = subprocess.check_output(
        ["git", "rev-parse", "--short=7", "HEAD"], cwd=ROOT, text=True
    ).strip()
    if subprocess.check_output(["git", "status", "--porcelain", "--", "."], cwd=ROOT, text=True):
        revision += "+changes"
    now = datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    (intermediate / "BuildStampGen.h").write_text(
        "#pragma once\n"
        f'#define CHATMSG_BUILD_COMMIT "{revision}"\n'
        f'#define CHATMSG_BUILD_TIME "{now}"\n'
        f'#define CHATMSG_BUILD_TEXT "{revision}, {now}"\n',
        encoding="utf-8",
    )

    project = ET.parse(ROOT / "GW2_Chat_Messages.vcxproj")
    sources = [
        ROOT / item.attrib["Include"].replace("\\", "/")
        for item in project.findall(".//{*}ClCompile[@Include]")
    ]
    includes = [
        intermediate, ROOT / "src", ROOT / "vendor/nexus", ROOT / "vendor/mumble",
        ROOT / "vendor/imgui", ROOT / "vendor/json/single_include",
    ]
    flags = ["-std=c++17", "-O2", "-DNDEBUG", "-DWIN32_LEAN_AND_MEAN", "-DNOMINMAX",
             "-D_WINDOWS", "-D_USRDLL", "-ffunction-sections", "-fdata-sections"]
    flags.extend(f"-I{directory}" for directory in includes)

    def compile_source(source):
        obj = intermediate / f"{source.stem}.o"
        run([compiler, *flags, "-c", source, "-o", obj])
        return obj

    resources = intermediate / "resources.o"
    run([windres, "-I", intermediate, "-O", "coff", "GW2_Chat_Messages.rc", resources], ROOT / "src")
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        objects = list(pool.map(compile_source, sources))
    dll = output / "GW2_Chat_Messages_zh_CN.dll"
    run([compiler, "-shared", "-static", "-Wl,--gc-sections", "-Wl,--exclude-all-symbols",
         "-o", dll, *objects, resources, "-lwinhttp", "-lversion", "-luser32", "-lshell32",
         "-lole32", "-luuid", "-lgdi32"])
    print(dll)

if __name__ == "__main__":
    main()
