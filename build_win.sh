#!/bin/bash
# Windows/MSYS2 UCRT64 build wrapper: overrides Makefile vars from the command line (Makefile untouched)
# Links the installed libabyssal_launcher / libabyssal_platform_glfw / libabyssal_engine from C:/msys64/usr/local
# (build + `./build_win.sh install` in abyssal-engine/{engine,platform/glfw,launcher} first).
export PATH=/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH MSYSTEM=UCRT64
unset TMPDIR
U=C:/msys64/usr/local
exec make "$@" TMP=C:/msys64/tmp TEMP=C:/msys64/tmp PKGCMD="pkg-config" PREFIX=$U \
  PKGCCFLAGS_LOCAL="-I$U/include -I$U/include/abyssal_engine -I$U/include/abyssal_platform_glfw -I$U/include/abyssal_launcher" \
  PKGCLIBS_LOCAL="-L$U/lib -Wl,-Bstatic -labyssal_launcher -labyssal_platform_glfw -labyssal_engine -lvulkan_utils -lc_utils -Wl,-Bdynamic -lvulkan-1" \
  PKGCLIBS_THIRD_PARTY="-L$U/lib -Wl,-Bstatic -lsqlite -linih -Wl,-Bdynamic"
