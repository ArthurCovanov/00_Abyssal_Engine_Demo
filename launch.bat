@echo off
:: Ajoute lib/dll au PATH avant d'exécuter le programme (DLLs du runtime
:: copiées dans bin/ par bld/Makefile_dlls).
set PATH=%PATH%;%~dp0\lib\dll
bin\main.exe
:: start "" "bin\main.exe"
::exit