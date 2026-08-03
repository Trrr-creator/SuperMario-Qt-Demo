@echo off
chcp 65001 >nul
echo ========================================
echo   超级马力欧 - 打包脚本
echo   Tr工作室
echo ========================================
echo.

set QT_DIR=C:\Qt\5.15.2\mingw81_32
set PATH=%QT_DIR%\bin;C:\Qt\Tools\mingw810_32\bin;%PATH%

echo [1/4] 清理旧文件...
if exist "installer\package" rmdir /s /q "installer\package"
mkdir "installer\package"

echo [2/4] 复制exe文件...
copy "debug\SuperMario.exe" "installer\package\" >nul
if errorlevel 1 (
    echo 复制失败！
    pause
    exit /b 1
)
echo    已复制 SuperMario.exe

echo [3/4] 收集Qt依赖...
"%QT_DIR%\bin\windeployqt.exe" --no-translations --no-opengl-sw --no-angle --no-system-d3d-compiler "installer\package\SuperMario.exe"
if errorlevel 1 (
    echo windeployqt失败！
    pause
    exit /b 1
)

echo [4/4] 打包完成！
echo.
dir "installer\package" /b
echo.
echo 文件已打包到: installer\package\
echo.
echo 下一步: 编译NSIS脚本生成安装程序
echo   右键 installer\SuperMario.nsi -^> Compile NSIS Script
echo.
pause