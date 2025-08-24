# XDG Base Directory 표준 개요

## 개요

XDG Base Directory 표준은 freedesktop.org에서 정의한 표준으로, Linux 및 Unix-like 시스템에서 사용자별 파일들을 체계적으로 관리하기 위한 디렉토리 구조를 정의합니다. 이 표준은 애플리케이션들이 설정 파일, 데이터 파일, 캐시 파일 등을 어디에 저장해야 하는지를 명확히 규정합니다.

## 표준의 목적

- **일관성**: 모든 애플리케이션이 동일한 규칙을 따름
- **정리**: 사용자 디렉토리를 체계적으로 유지
- **충돌 방지**: 애플리케이션 간 파일 충돌 최소화
- **백업 용이성**: 사용자 데이터의 체계적인 백업
- **포터블 앱 지원**: 설정이 사용자 디렉토리에 집중

## 주요 환경 변수

### 필수 환경 변수

| 환경 변수 | 기본값 | 용도 | 예시 경로 |
|-----------|--------|------|-----------|
| `XDG_DATA_HOME` | `$HOME/.local/share` | 사용자별 데이터 파일 | `~/.local/share/applications/` |
| `XDG_CONFIG_HOME` | `$HOME/.config` | 사용자별 설정 파일 | `~/.config/ffmpeg/` |
| `XDG_CACHE_HOME` | `$HOME/.cache` | 캐시 파일 | `~/.cache/ffmpeg/` |

### 선택적 환경 변수

| 환경 변수 | 기본값 | 용도 |
|-----------|--------|------|
| `XDG_DATA_DIRS` | `/usr/local/share:/usr/share` | 시스템 데이터 디렉토리들 |
| `XDG_CONFIG_DIRS` | `/etc/xdg` | 시스템 설정 디렉토리들 |
| `XDG_RUNTIME_DIR` | - | 런타임 파일 (세션별) |

## 디렉토리 구조 예시

```
$HOME/
├── .config/                    # XDG_CONFIG_HOME
│   ├── ffmpeg/
│   └── user-dirs.dirs
├── .local/
│   ├── bin/                   # 실행 파일 (XDG 표준은 아니지만 관행)
│   └── share/                 # XDG_DATA_HOME
│       ├── applications/
│       ├── fonts/
│       └── ffmpeg/
└── .cache/                    # XDG_CACHE_HOME
    ├── ffmpeg/
    └── thumbnails/
```

## FFMpegRuntime에서의 적용

### 현재 구현 (FFMpegRuntime.cpp:39)

```cpp
std::string binPath = homePath + "/.local/bin"; // XDG Base Directory 표준에 따른 경로
```

### 개선된 구현 예시

```cpp
#include <cstdlib>
#include <string>

// XDG Base Directory 환경 변수에서 경로 가져오기
std::string get_xdg_data_home() {
    const char* xdg_data_home = std::getenv("XDG_DATA_HOME");
    if (xdg_data_home) {
        return std::string(xdg_data_home);
    }
    // 기본값 반환
    const char* home = std::getenv("HOME");
    return std::string(home) + "/.local/share";
}

std::string get_xdg_config_home() {
    const char* xdg_config_home = std::getenv("XDG_CONFIG_HOME");
    if (xdg_config_home) {
        return std::string(xdg_config_home);
    }
    const char* home = std::getenv("HOME");
    return std::string(home) + "/.config";
}

std::string get_xdg_cache_home() {
    const char* xdg_cache_home = std::getenv("XDG_CACHE_HOME");
    if (xdg_cache_home) {
        return std::string(xdg_cache_home);
    }
    const char* home = std::getenv("HOME");
    return std::string(home) + "/.cache";
}
```

### 사용 예시

```cpp
// FFmpeg 바이너리 설치 경로 (관행에 따른 .local/bin)
std::string binPath = get_xdg_data_home() + "/../bin";

// FFmpeg 설정 파일 경로
std::string configPath = get_xdg_config_home() + "/ffmpeg";

// FFmpeg 캐시 파일 경로
std::string cachePath = get_xdg_cache_home() + "/ffmpeg";
```

## 표준 준수의 이점

### 1. 시스템 통합
- 데스크톱 환경과의 자연스러운 통합
- 표준 도구들(grep, find 등)과의 호환성

### 2. 사용자 경험
- 설정 파일의 중앙 집중화
- 백업 및 동기화 용이성

### 3. 개발 편의성
- 예측 가능한 파일 위치
- 충돌 없는 애플리케이션 배포

## 실제 애플리케이션들의 XDG 사용

### Firefox
```
~/.mozilla/firefox/          # 설정과 프로필
~/.cache/mozilla/firefox/    # 캐시
```

### VS Code
```
~/.config/Code/              # 설정
~/.vscode/                   # 확장 및 데이터
```

### Chrome/Chromium
```
~/.config/google-chrome/     # 설정
~/.cache/google-chrome/      # 캐시
```

## 구현 시 고려사항

### 1. 환경 변수 우선순위
```cpp
// 1. XDG_*_HOME 환경 변수 확인
// 2. 환경 변수가 없으면 기본 경로 사용
// 3. 기본 경로도 없으면 적절한 폴백 처리
```

### 2. 디렉토리 생성
```cpp
#include <filesystem>

std::filesystem::create_directories(binPath);
std::filesystem::create_directories(configPath);
```

### 3. 권한 설정
```cpp
// 실행 파일의 경우 실행 권한 부여
std::filesystem::permissions(binPath + "/ffmpeg",
    std::filesystem::perms::owner_exec |
    std::filesystem::perms::group_exec |
    std::filesystem::perms::others_exec,
    std::filesystem::perm_options::add);
```

## 크로스플랫폼 호환성

### Linux/Unix
- 완전한 XDG 표준 지원
- 모든 주요 데스크톱 환경에서 지원

### macOS
- 유사한 구조지만 다른 경로 사용
- `~/Library/Application Support/` 등

### Windows
- XDG 표준 미지원
- `%APPDATA%`, `%LOCALAPPDATA%` 등 사용

## 결론

XDG Base Directory 표준은 Linux/Unix 시스템에서 애플리케이션 파일 관리를 표준화하는 중요한 표준입니다. 이 표준을 준수함으로써:

1. **일관성 있는 사용자 경험** 제공
2. **시스템과의 자연스러운 통합** 가능
3. **더 나은 유지보수성** 확보
4. **사용자 데이터의 체계적인 관리** 가능

FFMpegRuntime과 같은 애플리케이션에서는 XDG 표준을 준수하여 사용자 디렉토리를 깔끔하게 유지하고, 다른 표준 준수 애플리케이션들과의 일관성을 유지하는 것이 좋습니다.

## 참고 자료

- [XDG Base Directory Specification](https://specifications.freedesktop.org/basedir-spec/basedir-spec-latest.html)
- [Arch Linux Wiki - XDG Base Directory](https://wiki.archlinux.org/title/XDG_Base_Directory)
- [freedesktop.org](https://www.freedesktop.org/)