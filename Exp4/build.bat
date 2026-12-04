@echo off
chcp 65001 >nul

REM ============================================
REM  一键编译脚本 build.bat
REM  用法：双击本文件，即可编译当前目录下的 C++ 项目
REM  基本无需改动，只要 .cpp 文件放在本目录即可
REM ============================================

REM 1. 切到本脚本所在目录（保证无论从哪双击都在项目目录里编译）
cd /d "%~dp0"

REM 2. 编译器路径（实验统一使用的 32 位 gcc 14.3）
set CC=C:\mingw-w64-gcc-14.3-stable-r43\bin\g++.exe

REM 3. 生成的可执行文件名（想改名字就改这一行）
set EXE=program.exe

REM 4. 检查当前目录有没有 .cpp 源文件
if not exist *.cpp (
    echo [提示] 当前目录没有找到 .cpp 源文件，请先把代码放到本目录。
    pause
    exit /b
)

REM 5. 编译：自动编译当前目录下所有 .cpp 文件
%CC% -std=c++17 -I. *.cpp -o %EXE%

REM 6. 根据编译结果给出提示
if errorlevel 1 (
    echo.
    echo [失败] 编译报错，请看上方错误信息。
) else (
    echo.
    echo [成功] 编译完成，生成了 %EXE%
)

echo.
pause
