@echo off
echo Configuring Lo Fi VST3 (JUCE 8)...
cmake -B build
if errorlevel 1 goto :err

echo Building Lo Fi VST3 (Release)...
cmake --build build --config Release --target LoFi_VST3
if errorlevel 1 goto :err

echo.
echo Build succeeded!
echo Output VST3: build\LoFi_artefacts\Release\VST3\Lo Fi.vst3
pause
exit /b 0

:err
echo.
echo Build failed! Check that CMake, Git, and Visual Studio C++ Build Tools are installed.
pause
exit /b 1
