@echo off

set MODE=%1

if not exist bin\obj mkdir bin\obj

for %%f in (src\*.c src\X-Splice\*.c) do (
    clang -Wall -Wextra -Isrc -Isrc/X-Splice -O2 -c %%f -o bin/obj/%%~nf.o
)

REM default: windowed (no console)
set LDFLAGS=-lSDL2 -Os -ffunction-sections -fdata-sections -s -mwindows

REM if argument is "debug", enable console
if "%MODE%"=="debug" (
    set LDFLAGS=-lSDL2 -ffunction-sections -fdata-sections
)

clang bin/obj/*.o -o bin/game.exe %LDFLAGS%

bin\game.exe