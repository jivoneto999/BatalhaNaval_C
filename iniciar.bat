@echo off
setlocal
cd /d "%~dp0"
set "GCC_DIR=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin"
set "PATH=%GCC_DIR%;%PATH%"
if not exist "%GCC_DIR%\gcc.exe" goto erro
if not exist main.c goto erro
if not exist funcoes.c goto erro
if not exist funcoes.h goto erro
cls
echo Compilando Batalha Naval...
"%GCC_DIR%\gcc.exe" -Wall -Wextra -std=c99 main.c funcoes.c -o batalha_naval.exe
if errorlevel 1 goto erro
echo Compilacao concluida!
pause
cls
batalha_naval.exe
pause
exit /b 0
:erro
echo Verifique os arquivos e as mensagens acima.
pause
exit /b 1
