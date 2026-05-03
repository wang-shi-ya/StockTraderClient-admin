@echo off

REM 设置Qt 6.9.1 MinGW环境
set QTDIR=D:\Qt\6.9.1\mingw_64
set PATH=%QTDIR%\bin;%QTDIR%\..\..\Tools\mingw1120_64\bin;%PATH%

REM 清理旧的构建文件
if exist build (rd /s /q build)
mkdir build
cd build

REM 运行qmake和make
echo 正在运行qmake...
%QTDIR%\bin\qmake.exe ..\StockTraderClient-admin.pro

if %errorlevel% equ 0 (
    echo qmake成功，正在编译...
    mingw32-make.exe -j4
    
    if %errorlevel% equ 0 (
        echo 编译成功！
        echo 可执行文件位置：%CD%\debug\StockTraderClient-admin.exe
    ) else (
        echo 编译失败！
    )
) else (
    echo qmake失败！
)

cd ..
pause
