@echo off
chcp 65001 >nul
echo ========================================
echo   超级马力欧 - 简易打包脚本
echo   Tr工作室
echo ========================================
echo.

echo [1/3] 创建打包目录...
if exist "SuperMario_Portable" rmdir /s /q "SuperMario_Portable"
mkdir "SuperMario_Portable"

echo [2/3] 复制文件...
if exist "release\SuperMario.exe" (
    copy "release\SuperMario.exe" "SuperMario_Portable\" >nul
) else if exist "debug\SuperMario.exe" (
    copy "debug\SuperMario.exe" "SuperMario_Portable\" >nul
    echo 注意: 使用的是Debug版本
) else (
    echo 错误: 未找到SuperMario.exe，请先编译项目
    pause
    exit /b 1
)

REM 复制Qt依赖（如果存在）
if exist "release\*.dll" copy "release\*.dll" "SuperMario_Portable\" >nul
if exist "debug\*.dll" copy "debug\*.dll" "SuperMario_Portable\" >nul

REM 复制平台插件
if exist "release\platforms" xcopy "release\platforms" "SuperMario_Portable\platforms\" /e /i /y >nul
if exist "debug\platforms" xcopy "debug\platforms" "SuperMario_Portable\platforms\" /e /i /y >nul

echo [3/3] 创建说明文件...
(
echo 超级马力欧 - 便携版
echo Tr工作室 出品
echo.
echo 运行方法:
echo 双击 SuperMario.exe 启动游戏
echo.
echo 操作说明:
echo   方向键 ← →  : 左右移动
echo   空格键 / ↑  : 跳跃
echo   P / ESC     : 暂停
echo   回车键      : 确认/开始
echo.
echo 游戏特色:
echo   - 经典像素风格画面
echo   - 丰富的关卡设计
echo   - 蘑菇道具变大
echo   - 金币收集系统
echo   - 敌人战斗
echo.
echo 注意: 如果无法运行，请安装 Visual C++ 运行库
echo 下载地址: https://aka.ms/vs/17/release/vc_redist.x64.exe
) > "SuperMario_Portable\说明.txt"

echo.
echo 打包完成！
echo 文件位置: SuperMario_Portable\
echo.
echo 提示: 可以将整个文件夹压缩成zip分发
echo.
pause