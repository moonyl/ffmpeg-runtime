# system() 함수 완전 가이드

## 개요

`system()` 함수는 C++ 표준 라이브러리에서 제공하는 함수로, 운영체제의 명령줄 인터프리터를 통해 외부 프로그램이나 명령을 실행할 수 있게 해줍니다. `<cstdlib>` 헤더에 정의되어 있으며, 주로 시스템 명령을 실행하거나 외부 프로그램의 존재 여부를 확인하는 데 사용됩니다.

## 함수 시그니처

```cpp
int system(const char* command);
```

### 매개변수

- `command`: 실행할 명령어 문자열
  - `const char*` 타입
  - 널 종료 문자열이어야 함
  - `nullptr`을 전달하면 명령 프로세서의 존재 여부만 확인

### 반환값

| 반환값 | 의미 |
|--------|------|
| `0` | 명령이 성공적으로 실행됨 (종료 코드가 0) |
| `0`이 아닌 양수 | 명령이 실패했거나 오류가 발생함 |
| `-1` | `system()` 함수 자체에서 오류 발생 (명령을 실행할 수 없음) |

## 동작 방식

1. **프로세스 생성**: 새로운 프로세스를 생성하여 명령을 실행
2. **명령 실행**: 운영체제의 기본 명령 인터프리터를 통해 명령 실행
3. **동기 실행**: 명령이 완료될 때까지 기다림
4. **표준 입출력 상속**: 부모 프로세스의 표준 입출력 스트림을 상속
5. **결과 반환**: 명령의 종료 코드를 반환

## FFMpegRuntime에서의 사용 예시

```cpp
// FFMpegRuntime.cpp:19-21
int result = system("ffmpeg -version > /dev/null 2>&1");

if (result == 0) {
    std::cout << "FFmpeg is already installed." << std::endl;
    return;
} else {
    std::cout << "FFmpeg is not installed. Starting automatic installation..." << std::endl;
    // 설치 프로세스 진행
}
```

### 예시 분석

1. **명령어**: `"ffmpeg -version > /dev/null 2>&1"`
   - `ffmpeg -version`: FFmpeg 버전 확인 명령
   - `> /dev/null`: 표준 출력을 버림
   - `2>&1`: 표준 오류도 표준 출력으로 리다이렉션

2. **목적**: FFmpeg가 설치되어 있는지 확인
   - `result == 0`: FFmpeg가 설치되어 있음
   - `result != 0`: FFmpeg가 설치되어 있지 않거나 실행할 수 없음

3. **출력 억제**: `> /dev/null 2>&1`을 사용하여 불필요한 출력을 숨김

## 보안 고려사항

### ⚠️ 잠재적 보안 위험

1. **명령 인젝션 취약점**
   ```cpp
   // 취약한 코드 예시
   std::string user_input = get_user_input();
   std::string command = "ls " + user_input;
   system(command.c_str());  // 사용자가 "; rm -rf /" 입력 시 위험
   ```

2. **권한 상승 가능성**
   - 높은 권한으로 실행되는 프로그램에서 system() 사용 시 주의

3. **환경 변수 의존성**
   - `PATH` 환경 변수에 의존하여 명령을 찾음

### 🔒 보안 권장사항

1. **하드코딩된 명령어 사용**
   ```cpp
   // 권장: 하드코딩된 안전한 명령어
   system("ffmpeg -version > /dev/null 2>&1");
   ```

2. **사용자 입력 검증**
   ```cpp
   // 사용자 입력을 사용할 경우 철저한 검증
   if (is_valid_filename(user_input)) {
       std::string command = "ls " + user_input;
       system(command.c_str());
   }
   ```

3. **최소 권한 원칙**
   - 필요한 최소한의 권한으로 실행

## 대안 함수들

### 1. popen() 함수

```cpp
#include <cstdio>

FILE* pipe = popen("ffmpeg -version", "r");
if (pipe) {
    char buffer[128];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        // 출력 처리
    }
    pclose(pipe);
}
```

**장점**:
- 명령어의 출력을 읽을 수 있음
- 더 세밀한 제어 가능

### 2. fork() + exec() 함수들

```cpp
#include <unistd.h>
#include <sys/wait.h>

pid_t pid = fork();
if (pid == 0) {
    // 자식 프로세스
    execlp("ffmpeg", "ffmpeg", "-version", nullptr);
    exit(1);
} else if (pid > 0) {
    // 부모 프로세스
    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) {
        int exit_code = WEXITSTATUS(status);
        // exit_code 처리
    }
}
```

**장점**:
- 더 안전하고 유연함
- 세밀한 프로세스 제어 가능

### 3. std::filesystem (C++17)

```cpp
#include <filesystem>

if (std::filesystem::exists("/usr/bin/ffmpeg")) {
    // FFmpeg가 존재함
}
```

**장점**:
- 파일 존재 여부만 확인할 때 유용
- system() 호출이 필요 없음

## 크로스플랫폼 호환성

### Unix/Linux 시스템
- `/bin/sh` 또는 기본 쉘 사용
- POSIX 표준 준수

### Windows 시스템
- `cmd.exe` 사용
- 명령어 해석 방식이 다를 수 있음

### 플랫폼별 고려사항

```cpp
#ifdef _WIN32
    // Windows
    int result = system("where ffmpeg > nul 2>&1");
#else
    // Unix/Linux
    int result = system("which ffmpeg > /dev/null 2>&1");
#endif
```

## 에러 처리

### 올바른 에러 처리 예시

```cpp
int result = system("ffmpeg -version > /dev/null 2>&1");

if (result == -1) {
    // system() 함수 자체의 오류
    std::cerr << "system() 함수 실행 실패" << std::endl;
} else if (result == 0) {
    // 명령 성공
    std::cout << "FFmpeg가 설치되어 있습니다." << std::endl;
} else {
    // 명령 실패
    std::cout << "FFmpeg가 설치되어 있지 않습니다." << std::endl;
}
```

## 성능 고려사항

1. **프로세스 생성 오버헤드**
   - 새로운 프로세스를 생성하므로 상대적으로 느림
   - 빈번한 호출은 성능 저하를 일으킬 수 있음

2. **메모리 사용**
   - 새로운 프로세스의 메모리 공간 필요

3. **실행 시간**
   - 외부 명령어 실행 시간에 따라 달라짐

## 결론

`system()` 함수는 간단한 시스템 명령 실행에 유용하지만, 다음과 같은 경우에 적합합니다:

### ✅ 적합한 사용 사례
- 프로그램 설치 상태 확인
- 간단한 시스템 명령 실행
- 외부 도구의 존재 여부 확인
- 개발/테스트 환경에서만 사용

### ❌ 피해야 할 경우
- 사용자 입력을 직접 명령어에 포함시킬 때
- 보안이 중요한 프로덕션 코드
- 빈번한 호출이 필요한 경우
- 세밀한 제어가 필요한 경우

### 💡 권장사항
1. 가능하면 더 안전한 대안 함수 사용
2. 사용자 입력은 철저히 검증
3. 에러 처리를 철저히 구현
4. 플랫폼별 호환성 고려

FFMpegRuntime에서의 사용은 적절하며, 하드코딩된 안전한 명령어를 사용하므로 보안상 문제가 되지 않습니다.