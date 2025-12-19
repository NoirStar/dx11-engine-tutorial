# VS Code 설치 및 C++ 개발 환경 설정

## 📋 개요

게임 엔진 개발을 위해 VS Code와 MSVC 컴파일러, CMake를 사용합니다.
가볍고 빠른 VS Code로 전문적인 C++ 개발 환경을 구축합니다.

---

## 1. 필수 도구 설치

### 1.1 VS Code 설치

1. [VS Code 다운로드 페이지](https://code.visualstudio.com/)로 이동
2. Windows용 다운로드 및 설치
3. 설치 옵션에서 "PATH에 추가" 체크

### 1.2 Visual Studio Build Tools 설치 (컴파일러)

VS Code는 에디터일 뿐, C++ 컴파일러가 필요합니다.

1. [Visual Studio Build Tools](https://visualstudio.microsoft.com/visual-cpp-build-tools/) 다운로드
2. 설치 프로그램 실행
3. 다음 워크로드 선택:

```
☑️ C++를 사용한 데스크톱 개발 (Desktop development with C++)
```

4. 개별 구성 요소에서 확인:

```
☑️ Windows 10/11 SDK (10.0.22621.0 이상)
☑️ MSVC v143 - VS 2022 C++ x64/x86 빌드 도구
☑️ C++ CMake tools for Windows
```

### 1.3 CMake 설치

1. [CMake 다운로드](https://cmake.org/download/)에서 Windows Installer 다운로드
2. 설치 시 **"Add CMake to the system PATH"** 선택
3. 설치 완료 후 터미널에서 확인:

```powershell
cmake --version
# cmake version 3.28.0 이상이면 OK
```

### 1.4 Ninja 설치 (빌드 도구)

1. [Ninja Releases](https://github.com/ninja-build/ninja/releases)에서 `ninja-win.zip` 다운로드
2. 압축 해제 후 `ninja.exe`를 `C:\Tools\ninja\` 폴더에 복사
3. 환경 변수 PATH에 `C:\Tools\ninja` 추가

또는 PowerShell에서:
```powershell
winget install Ninja-build.Ninja
```

---

## 2. VS Code 확장 설치

### 2.1 필수 확장

VS Code를 열고 확장 탭(Ctrl+Shift+X)에서 설치:

| 확장 | ID | 설명 |
|------|-----|------|
| C/C++ | ms-vscode.cpptools | IntelliSense, 디버깅 |
| C/C++ Extension Pack | ms-vscode.cpptools-extension-pack | 종합 패키지 |
| CMake | twxs.cmake | CMake 문법 지원 |
| CMake Tools | ms-vscode.cmake-tools | CMake 통합 |

### 2.2 권장 확장

| 확장 | ID | 설명 |
|------|-----|------|
| Error Lens | usernamehw.errorlens | 에러 인라인 표시 |
| Better C++ Syntax | jeff-hykin.better-cpp-syntax | 향상된 문법 하이라이팅 |
| GitLens | eamodio.gitlens | Git 통합 |
| Material Icon Theme | pkief.material-icon-theme | 아이콘 테마 |

---

## 3. 프로젝트 구조 생성

### 3.1 폴더 구조

```
DX11Engine/
├── CMakeLists.txt           # CMake 빌드 설정
├── CMakePresets.json        # CMake 프리셋
├── .vscode/
│   ├── settings.json        # VS Code 설정
│   ├── launch.json          # 디버그 설정
│   └── tasks.json           # 빌드 태스크
├── src/
│   └── main.cpp             # 진입점
├── shaders/                 # HLSL 쉐이더
└── assets/                  # 리소스
```

### 3.2 CMakeLists.txt 작성

프로젝트 루트에 `CMakeLists.txt` 생성:

```cmake
cmake_minimum_required(VERSION 3.20)
project(DX11Engine VERSION 1.0 LANGUAGES CXX)

# C++20 표준 설정
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 출력 디렉터리 설정
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 소스 파일
file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/*.h"
)

# 실행 파일 생성 (WIN32 = 콘솔 창 없음)
add_executable(${PROJECT_NAME} WIN32 ${SOURCES})

# DirectX 11 라이브러리 링크
target_link_libraries(${PROJECT_NAME} PRIVATE
    d3d11
    dxgi
    d3dcompiler
    dxguid
)

# 포함 디렉터리
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# Windows 전용 설정
if(MSVC)
    # 유니코드 사용
    target_compile_definitions(${PROJECT_NAME} PRIVATE UNICODE _UNICODE)
    
    # 경고 레벨 4
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    
    # Debug 빌드에서 콘솔도 표시 (디버깅용)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS_DEBUG "/SUBSYSTEM:CONSOLE"
        LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS"
    )
endif()
```

### 3.3 CMakePresets.json 작성

```json
{
    "version": 6,
    "configurePresets": [
        {
            "name": "windows-base",
            "hidden": true,
            "generator": "Ninja",
            "binaryDir": "${sourceDir}/build/${presetName}",
            "installDir": "${sourceDir}/install/${presetName}",
            "cacheVariables": {
                "CMAKE_C_COMPILER": "cl.exe",
                "CMAKE_CXX_COMPILER": "cl.exe"
            },
            "condition": {
                "type": "equals",
                "lhs": "${hostSystemName}",
                "rhs": "Windows"
            }
        },
        {
            "name": "x64-debug",
            "displayName": "x64 Debug",
            "inherits": "windows-base",
            "architecture": {
                "value": "x64",
                "strategy": "external"
            },
            "cacheVariables": {
                "CMAKE_BUILD_TYPE": "Debug"
            }
        },
        {
            "name": "x64-release",
            "displayName": "x64 Release",
            "inherits": "windows-base",
            "architecture": {
                "value": "x64",
                "strategy": "external"
            },
            "cacheVariables": {
                "CMAKE_BUILD_TYPE": "Release"
            }
        }
    ],
    "buildPresets": [
        {
            "name": "x64-debug-build",
            "configurePreset": "x64-debug"
        },
        {
            "name": "x64-release-build",
            "configurePreset": "x64-release"
        }
    ]
}
```

---

## 4. VS Code 설정 파일

### 4.1 .vscode/settings.json

```json
{
    "cmake.configureOnOpen": true,
    "cmake.buildDirectory": "${workspaceFolder}/build/${buildPreset}",
    "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
    "files.associations": {
        "*.hlsl": "hlsl",
        "*.hlsli": "hlsl"
    },
    "editor.formatOnSave": true,
    "C_Cpp.clang_format_fallbackStyle": "{ BasedOnStyle: Microsoft, IndentWidth: 4 }"
}
```

### 4.2 .vscode/launch.json

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug (MSVC)",
            "type": "cppvsdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/x64-debug/bin/DX11Engine.exe",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [],
            "console": "integratedTerminal"
        },
        {
            "name": "Release",
            "type": "cppvsdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/x64-release/bin/DX11Engine.exe",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": []
        }
    ]
}
```

### 4.3 .vscode/tasks.json

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "CMake: Configure (Debug)",
            "type": "shell",
            "command": "cmake",
            "args": ["--preset", "x64-debug"],
            "group": "build",
            "problemMatcher": []
        },
        {
            "label": "CMake: Build (Debug)",
            "type": "shell",
            "command": "cmake",
            "args": ["--build", "--preset", "x64-debug-build"],
            "group": {
                "kind": "build",
                "isDefault": true
            },
            "problemMatcher": "$msCompile"
        },
        {
            "label": "CMake: Build (Release)",
            "type": "shell",
            "command": "cmake",
            "args": ["--build", "--preset", "x64-release-build"],
            "group": "build",
            "problemMatcher": "$msCompile"
        },
        {
            "label": "Clean",
            "type": "shell",
            "command": "cmake",
            "args": ["--build", "--preset", "x64-debug-build", "--target", "clean"],
            "problemMatcher": []
        }
    ]
}
```

---

## 5. 빌드 테스트

### 5.1 테스트 코드 작성

`src/main.cpp` 파일 생성:

```cpp
// 현대 C++20 스타일 테스트
#include <iostream>
#include <format>  // C++20

int main()
{
    std::cout << std::format("Hello, DX11 Engine! C++{}\n", 20);
    return 0;
}
```

### 5.2 Developer Command Prompt 사용

**중요**: MSVC 컴파일러를 사용하려면 환경 변수가 설정된 터미널이 필요합니다.

**방법 1: VS Code에서 Developer Terminal 열기**
1. `Ctrl+Shift+P` → "Terminal: Select Default Profile"
2. "Developer Command Prompt for VS 2022" 또는 "Developer PowerShell for VS 2022" 선택

**방법 2: 시작 메뉴에서 열기**
1. 시작 메뉴에서 "Developer Command Prompt for VS 2022" 검색
2. 해당 터미널에서 `code .` 명령으로 VS Code 실행

### 5.3 빌드 및 실행

1. `Ctrl+Shift+P` → "CMake: Configure" 실행
2. `Ctrl+Shift+B` → 빌드 (기본: Debug)
3. `F5` → 디버그 실행

콘솔에 `Hello, DX11 Engine! C++20`이 출력되면 성공!

---

## 6. 유용한 VS Code 단축키

| 단축키 | 기능 |
|--------|------|
| F5 | 디버그 시작 |
| Ctrl+F5 | 디버그 없이 실행 |
| Ctrl+Shift+B | 빌드 |
| F12 | 정의로 이동 |
| Alt+← | 이전 위치로 이동 |
| Ctrl+Shift+O | 심볼 이동 |
| Ctrl+P | 파일 빠른 열기 |
| Ctrl+Shift+P | 명령 팔레트 |
| Ctrl+/ | 주석 토글 |
| Alt+Shift+F | 문서 포맷 |

---

## 7. 자주 발생하는 문제 해결

### 7.1 "cl.exe를 찾을 수 없음"

**원인**: MSVC 환경 변수가 설정되지 않음

**해결**:
1. Developer Command Prompt에서 VS Code 실행
2. 또는 CMakePresets.json에서 컴파일러 경로 직접 지정

### 7.2 IntelliSense가 작동하지 않음

**해결**:
1. `Ctrl+Shift+P` → "C/C++: Edit Configurations (UI)"
2. 컴파일러 경로 확인
3. Include path에 필요한 경로 추가

### 7.3 빌드 후 실행 파일이 없음

**확인**:
```powershell
ls build/x64-debug/bin/
```

---

## ✅ 체크리스트

- [ ] VS Code 설치 완료
- [ ] Visual Studio Build Tools 설치 완료
- [ ] CMake 설치 및 PATH 확인
- [ ] 필수 VS Code 확장 설치
- [ ] CMakeLists.txt 작성 완료
- [ ] 프로젝트 Configure 성공
- [ ] Hello World 빌드 및 실행 성공

---

## 🔗 다음 문서

[Windows SDK와 DirectX](02-windows-sdk-directx.md)로 이동하세요.
