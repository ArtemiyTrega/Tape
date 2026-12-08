@echo off
rem ============================================================
rem  TapeGhost: download and unpack JUCE 8.0.15 into the JUCE folder
rem  Run from the project root (next to CMakeLists.txt).
rem ============================================================
if exist JUCE\CMakeLists.txt (
    echo JUCE already present - nothing to do.
    exit /b 0
)

echo Downloading JUCE 8.0.15 (~50 MB)...
curl -L -o juce.zip https://github.com/juce-framework/JUCE/releases/download/8.0.15/juce-8.0.15-windows.zip
if errorlevel 1 goto :err

tar -xf juce.zip
if errorlevel 1 goto :err

rem The folder inside the zip is named juce-8.0.15-windows - rename to JUCE
if not exist JUCE for /d %%D in (juce-8.0.15*) do ren "%%D" JUCE

if not exist JUCE\CMakeLists.txt goto :err
del juce.zip
echo Done: JUCE folder is ready.
exit /b 0

:err
echo FAILED. Download manually from:
echo   https://github.com/juce-framework/JUCE/releases/tag/8.0.15
echo Extract into the project folder and rename juce-8.0.15-windows to JUCE.
exit /b 1
