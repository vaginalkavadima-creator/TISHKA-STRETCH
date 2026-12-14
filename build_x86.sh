#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD="$ROOT/build"
mkdir -p "$BUILD/imports"
CLANG_CL="${CLANG_CL:-clang-cl}"
LLD_LINK="${LLD_LINK:-lld-link}"
LLVM_AR="${LLVM_AR:-llvm-ar}"
LLVM_OBJDUMP="${LLVM_OBJDUMP:-llvm-objdump}"
python3 "$ROOT/tools/make_import_libs.py" "$BUILD/imports" "$(command -v "$LLVM_AR")"
"$CLANG_CL" --target=i686-pc-windows-msvc /c /nologo /O2 /GS- /Zl /GR- /EHs-c- /Oi /W4 \
  /Fo"$BUILD/tishka_stretch_control.obj" "$ROOT/src/tishka_stretch_control.c"
"$LLD_LINK" /nologo /dll /machine:x86 /nodefaultlib /entry:DllMain@12 \
  /subsystem:windows /dynamicbase /nxcompat \
  /out:"$BUILD/TISHKA_STRETCH.dll" /implib:"$BUILD/TISHKA_STRETCH.lib" \
  "$BUILD/tishka_stretch_control.obj" "$BUILD/imports/kernel32.lib" \
  "$BUILD/imports/user32.lib" "$BUILD/imports/advapi32.lib"
cp "$BUILD/TISHKA_STRETCH.dll" "$BUILD/TISHKA_STRETCH.asi"
file "$BUILD/TISHKA_STRETCH.dll" "$BUILD/TISHKA_STRETCH.asi"
"$LLVM_OBJDUMP" -p "$BUILD/TISHKA_STRETCH.dll" > "$BUILD/pe-inspection.txt"
sha256sum "$BUILD/TISHKA_STRETCH.dll" "$BUILD/TISHKA_STRETCH.asi" > "$BUILD/SHA256SUMS.txt"
