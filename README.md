# FFmpeg Runtime 라이브러리

FFmpeg Runtime은 C++ 애플리케이션에서 FFmpeg를 쉽게 설치하고 사용할 수 있도록 도와주는 라이브러리입니다. FFmpeg가 설치되어 있지 않은 경우 자동으로 다운로드 및 설치하며, 간단한 인터페이스로 FFmpeg 명령어를 실행할 수 있습니다.

## 특징

- **자동 FFmpeg 설치**: FFmpeg가 설치되어 있지 않은 경우 자동으로 다운로드 및 설치
- **간단한 API**: 직관적인 인터페이스로 FFmpeg 명령어 실행
- **SRP 준수**: 단일 책임 원칙에 따라 설계된 모듈화된 구조
- **크로스 플랫폼**: Linux, macOS, Windows에서 동작
- **Google Test 통합**: 단위 테스트를 위한 Google Test 및 Google Mock
- **C++20 지원**: 최신 C++ 표준 사용

## 프로젝트 구조

```
ffmpeg-runtime/
├── CMakeLists.txt                    # 메인 CMake 파일
├── src/                              # 라이브러리 소스 코드
│   ├── CMakeLists.txt
│   ├── FFMpegRuntime.hpp            # 호환성 인터페이스
│   ├── FFMpegRuntime.cpp            # 호환성 구현
│   ├── FFMpegInstaller.hpp          # FFmpeg 설치 담당
│   ├── FFMpegInstaller.cpp          # FFmpeg 설치 구현
│   ├── FFMpegExecutor.hpp           # 명령어 실행 담당
│   └── FFMpegExecutor.cpp           # 명령어 실행 구현
├── tests/                            # Google Test 기반 테스트
│   ├── CMakeLists.txt
│   ├── test_FFMpegInstaller.cpp     # 설치 기능 테스트
│   └── test_FFMpegExecutor.cpp      # 실행 기능 테스트
├── example/                          # 사용 예제
│   ├── CMakeLists.txt
│   └── ffmpeg_rt_usage.cpp          # 기본 사용법 예제
└── README.md
```

## 설치 및 사용 방법

### 1. 라이브러리 빌드

```bash
# 빌드 디렉토리 생성 및 이동
mkdir build
cd build

# CMake 구성
cmake ..

# 빌드
make

# 테스트 실행 (선택사항)
ctest
```

### 2. C++ 프로젝트에서 사용

#### 간단한 사용법 (권장)

```cpp
#include "FFMpegInstaller.hpp"
#include "FFMpegExecutor.hpp"

int main() {
    // FFmpeg 설치 담당 클래스
    FFMpegInstaller installer;

    // FFmpeg 명령어 실행 담당 클래스
    FFMpegExecutor executor;

    // FFmpeg 설치 (필요한 경우에만)
    installer.install();

    // FFmpeg 명령어 실행 (예: 버전 확인)
    executor.execute("-version");

    // 비디오 변환 예제
    executor.execute("-i input.mp4 -c:v libx264 -c:a aac output.mp4");

    return 0;
}
```

#### 기존 호환성 인터페이스 사용

```cpp
#include "FFMpegRuntime.hpp"

int main() {
    FFMpegRuntime ffmpeg;

    // 설치 및 명령어 실행
    ffmpeg.install();
    ffmpeg.execute("-version");

    return 0;
}
```

### 3. 주요 클래스 설명

#### FFMpegInstaller
- **역할**: FFmpeg 자동 설치
- **메소드**: `install()` - FFmpeg 다운로드, 압축 해제, PATH 설정

#### FFMpegExecutor
- **역할**: FFmpeg 명령어 실행
- **메소드**: `execute(parameter)` - FFmpeg 명령어 실행
- **특징**: 설치 상태 자동 확인 및 필요시 설치 수행

#### FFMpegRuntime (호환성)
- **역할**: 기존 코드와의 호환성 유지
- **권장**: 새 프로젝트에서는 FFMpegInstaller/FFMpegExecutor 직접 사용

## 시스템 요구사항

- **운영체제**: Linux, macOS, Windows
- **C++ 표준**: C++20
- **빌드 시스템**: CMake 3.20+
- **컴파일러**: GCC 9+, Clang 10+, MSVC 2019+
- **의존성**: curl (FFmpeg 다운로드용)

## 라이선스

MIT

## 기여하기

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request