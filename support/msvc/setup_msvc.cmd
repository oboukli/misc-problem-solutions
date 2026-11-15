REM  Copyright (c) Omar Boukli-Hacene. All rights reserved.
REM  Distributed under an MIT-style license that can be
REM  found in the LICENSE file.

REM  SPDX-License-Identifier: MIT

@echo off

set "VS_ARCH=%~1"
if not defined VS_ARCH set "VS_ARCH=x64"
set "VS_FOUND="

for /f "usebackq tokens=*" %%i in (`
  "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" ^
  -latest ^
  -products * ^
  -property installationPath
`) do (
  set "VS_FOUND=1"
  if /I "%VS_ARCH%"=="arm64" (
    if exist "%%i\VC\Auxiliary\Build\vcvarsarm64.bat" (
      call "%%i\VC\Auxiliary\Build\vcvarsarm64.bat"
    ) else (
      echo ARM64 MSVC tools were not found in %%i>&2
      exit /b 1
    )
  ) else (
    if exist "%%i\VC\Auxiliary\Build\vcvars64.bat" (
      call "%%i\VC\Auxiliary\Build\vcvars64.bat"
    ) else (
      echo x64 MSVC tools were not found in %%i>&2
      exit /b 1
    )
  )
)

if not defined VS_FOUND (
  echo Visual Studio was not found>&2
  exit /b 1
)
