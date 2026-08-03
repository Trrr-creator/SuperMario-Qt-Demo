@echo off
chcp 65001 >nul
echo ========================================
echo   超级马力欧 - 打包脚本
echo   Tr工作室
echo ========================================
echo.

REM 设置Qt路径（请根据实际Qt安装路径修改）
set QT_DIR=C:\Qt\5.15.2\msvc2019_64
set VS_DIR=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community

REM 检查Qt目录
if not exist "%QT_DIR%\bin\qmake.exe" (
    echo 错误: 未找到Qt，请修改脚本中的QT_DIR路径
    echo 当前路径: %QT_DIR%
    pause
    exit /b 1
)

echo [1/4] 清理旧文件...
if exist "installer\package" rmdir /s /q "installer\package"
mkdir "installer\package"

echo [2/4] 编译Release版本...
cd /d "%~dp0"

REM 使用qmake生成Makefile
"%QT_DIR%\bin\qmake.exe" SuperMario.pro -spec win32-msvc "CONFIG+=release" "CONFIG+=qml_release"
if errorlevel 1 (
    echo qmake失败！
    pause
    exit /b 1
)

REM 编译
nmake release
if errorlevel 1 (
    echo 编译失败！
    pause
    exit /b 1
)

echo [3/4] 收集依赖文件...
copy "release\SuperMario.exe" "installer\package\" >nul

REM 使用windeployqt收集Qt依赖
"%QT_DIR%\bin\windeployqt.exe" --no-translations --no-opengl-sw --no-angle "installer\package\SuperMario.exe"
if errorlevel 1 (
    echo windeployqt失败！
    pause
    exit /b 1
)

echo [4/4] 打包完成！
echo.
echo 程序文件已打包到: installer\package\
echo.
echo 下一步:
echo 1. 安装NSIS (https://nsis.sourceforge.io/Download)
echo 2. 右键 installer\SuperMario.nsi 选择 "Compile NSIS Script"
echo 3. 生成的安装程序在 installer\SuperMario_Setup.exe
echo.
pause