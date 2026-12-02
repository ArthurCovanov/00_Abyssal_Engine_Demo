#!/bin/bash
# Windows/MSYS2 build wrapper: overrides Makefile vars from the command line (Makefile untouched).
# No machine-specific path, everything is derived from the running MSYS2 environment:
#   toolchain bin  = $MSYSTEM_PREFIX/bin (genuine MSYS2 UCRT64 shell, checked by bld/msys2_env.sh)
#   install prefix = `cygpath -m /usr/local` (native path), override with ABYSSAL_LOCAL_PREFIX=<dir>
#   temp directory = `cygpath -m /tmp` (native tools reject a POSIX TMPDIR)
# Outside a genuine MSYS2 UCRT64 shell (Git Bash, MSYS...) the script re-executes itself there, or stops
# with an actionable message (bld/msys2_env.sh, verbatim copy of abyssal-engine engine/bld/msys2_env.sh).
# Links installed libabyssal_launcher / libabyssal_platform_glfw / libabyssal_engine from the prefix
# (build + `./build_win.sh install` in abyssal-engine/{engine,platform/glfw,launcher} first).
# Linux: unchanged, native tools.
. "$(dirname "$0")/bld/msys2_env.sh" && msys2_enter "$0" "$@" || exit 2
unset TMPDIR
# Native path when cygpath exists (MSYS2/Cygwin); the POSIX path as-is elsewhere (Linux, other shells)
native_path() { if command -v cygpath >/dev/null 2>&1; then cygpath -m "$1"; else printf '%s\n' "$1"; fi; }
U="${ABYSSAL_LOCAL_PREFIX:-$(native_path /usr/local)}"
T="$(native_path "${TMPDIR:-/tmp}")"
exec make "$@" TMP="$T" TEMP="$T" PKGCMD="pkg-config" PREFIX="$U" \
  PKGCCFLAGS_LOCAL="-I$U/include -I$U/include/abyssal_engine -I$U/include/abyssal_platform_glfw -I$U/include/abyssal_launcher" \
  PKGCLIBS_LOCAL="-L$U/lib -Wl,-Bstatic -labyssal_launcher -labyssal_platform_glfw -labyssal_engine -lvulkan_utils -lc_utils -Wl,-Bdynamic -lvulkan-1" \
  PKGCLIBS_THIRD_PARTY="-L$U/lib -Wl,-Bstatic -lsqlite -linih -Wl,-Bdynamic"
