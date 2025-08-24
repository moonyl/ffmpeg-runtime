# 표준 출력 캡처 가이드

## 개요

표준 출력(`stdout`)을 캡처하는 것은 프로그램이 콘솔에 출력하는 메시지를 메모리에 저장하여 나중에 분석할 수 있게 하는 기술입니다. 이는 특히 테스트 코드에서 프로그램의 출력을 검증하거나 로깅 목적으로 유용합니다.

## 기본 개념

### 스트림 버퍼(Stream Buffer)
C++에서 `std::cout`은 `std::streambuf`를 통해 실제 출력을 수행합니다. 스트림 버퍼를 교체함으로써 출력 대상을 변경할 수 있습니다.

### stringstream의 역할
`std::stringstream`은 메모리상의 문자열 스트림으로, 출력을 메모리에 저장하는 데 사용됩니다.

## FFMpegRuntime 테스트에서의 적용

### 실제 코드 예시
```cpp
// tests/test_FFMpegRuntime.cpp:49-57
// 출력을 캡처하기 위해 stringstream을 사용
std::stringstream buffer;
std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());

// install() 메서드 호출
runtime->install();

// 출력을 복원
std::cout.rdbuf(oldCout);
```

## 단계별 구현 방법

### 1. 캡처 준비

```cpp
#include <iostream>
#include <sstream>

// 1. stringstream 객체 생성 (출력 저장용)
std::stringstream buffer;

// 2. 현재 cout의 스트림 버퍼 포인터 저장
std::streambuf* oldCout = std::cout.rdbuf();

// 3. cout의 스트림 버퍼를 stringstream의 버퍼로 교체
std::cout.rdbuf(buffer.rdbuf());
```

### 2. 출력 캡처 실행

```cpp
// 이제부터 std::cout으로 출력되는 모든 내용은 buffer에 저장됨
std::cout << "Hello, World!" << std::endl;
runtime->install();  // 이 함수의 모든 출력도 캡처됨
```

### 3. 캡처된 출력 사용

```cpp
// 4. 캡처된 출력을 문자열로 변환
std::string capturedOutput = buffer.str();

// 5. 출력 분석
if (capturedOutput.find("FFmpeg is already installed") != std::string::npos) {
    // 테스트 성공
}
```

### 4. 스트림 복원

```cpp
// 6. 반드시 원래 스트림 버퍼로 복원해야 함
std::cout.rdbuf(oldCout);
```

## 완전한 예시

```cpp
#include <iostream>
#include <sstream>
#include <string>

void captureStdoutExample() {
    // 캡처 준비
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf(buffer.rdbuf());

    // 테스트할 함수 실행
    std::cout << "Starting process..." << std::endl;
    std::cout << "Processing data..." << std::endl;
    std::cout << "Process completed." << std::endl;

    // 출력 캡처
    std::string output = buffer.str();

    // 스트림 복원
    std::cout.rdbuf(oldCout);

    // 결과 출력
    std::cout << "Captured output:" << std::endl;
    std::cout << output << std::endl;
}
```

## FFMpegRuntime 테스트에서의 활용

### 테스트 케이스 구조
```cpp
TEST_F(FFMpegRuntimeTest, InstallMethodProducesOutput) {
    // 캡처 준비
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf(buffer.rdbuf());

    // 테스트 대상 실행
    runtime->install();

    // 스트림 복원
    std::cout.rdbuf(oldCout);

    // 출력 검증
    std::string output = buffer.str();
    EXPECT_FALSE(output.empty());
    EXPECT_TRUE(output.find("Checking if FFmpeg is installed") != std::string::npos);
}
```

## 장단점

### 장점
1. **비침투성**: 테스트할 코드를 수정할 필요 없음
2. **유연성**: 모든 `std::cout` 출력을 캡처 가능
3. **단순성**: 구현이 간단하고 직관적
4. **표준 호환**: C++ 표준 라이브러리만 사용

### 단점
1. **스레드 안전성**: 멀티스레드 환경에서 주의 필요
2. **RAII 미지원**: 예외 발생 시 스트림 복원이 안 될 수 있음
3. **전역 상태 변경**: 프로그램 전체에 영향

## RAII 패턴을 사용한 안전한 구현

```cpp
#include <iostream>
#include <sstream>

class CoutCapture {
private:
    std::stringstream buffer_;
    std::streambuf* oldCout_;

public:
    CoutCapture() {
        oldCout_ = std::cout.rdbuf(buffer_.rdbuf());
    }

    ~CoutCapture() {
        std::cout.rdbuf(oldCout_);
    }

    std::string getOutput() const {
        return buffer_.str();
    }
};

// 사용 예시
TEST_F(FFMpegRuntimeTest, InstallMethodProducesOutputSafe) {
    CoutCapture capture;

    runtime->install();  // 출력이 자동으로 캡처됨

    std::string output = capture.getOutput();
    EXPECT_FALSE(output.empty());
} // capture 소멸자에서 스트림이 자동 복원됨
```

## 대안 방법들

### 1. freopen() 사용
```cpp
#include <cstdio>

void captureWithFreopen() {
    freopen("/dev/null", "w", stdout);  // 출력을 버림
    // 또는 임시 파일로 리다이렉션
}
```

### 2. dup()와 pipe() 사용 (Unix/Linux)
```cpp
#include <unistd.h>

void captureWithPipe() {
    int pipefd[2];
    pipe(pipefd);

    int oldStdout = dup(STDOUT_FILENO);
    dup2(pipefd[1], STDOUT_FILENO);

    // 출력 캡처
    close(pipefd[1]);
    char buffer[1024];
    read(pipefd[0], buffer, sizeof(buffer));

    // 복원
    dup2(oldStdout, STDOUT_FILENO);
}
```

### 3. Boost.IOStreams 사용
```cpp
#include <boost/iostreams/stream.hpp>
#include <boost/iostreams/device/array.hpp>

// 더 강력한 캡처 기능 제공
```

## 멀티스레드 고려사항

### 문제점
```cpp
// 여러 스레드가 동시에 cout을 사용할 때
std::thread t1([] { std::cout << "Thread 1" << std::endl; });
std::thread t2([] { std::cout << "Thread 2" << std::endl; });
```

### 해결 방안
1. **뮤텍스 사용**: 출력 전후로 락
2. **스레드 로컬**: 각 스레드별 스트림 사용
3. **원자적 출력**: 한 번에 완전한 메시지 출력

## 주의사항

### 1. 예외 안전성
```cpp
try {
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf(buffer.rdbuf());

    // 위험한 작업
    runtime->install();

    std::cout.rdbuf(oldCout);  // 예외 발생 시 이 줄이 실행되지 않을 수 있음
} catch (...) {
    // 스트림 복원 누락!
}
```

### 2. 버퍼 플러시
```cpp
// 출력을 즉시 확인하기 위해
std::cout << "Message" << std::endl;  // endl이 버퍼를 플러시함
std::cout.flush();  // 명시적 플러시
```

### 3. 출력 인코딩
```cpp
// 다양한 로케일 고려
std::locale::global(std::locale(""));
```

## 실제 테스트 케이스 분석

FFMpegRuntime 테스트에서 이 기술을 사용한 이유:

1. **비파괴적 테스트**: `install()` 함수의 코드를 수정하지 않고도 출력 검증
2. **자동화된 검증**: 설치 과정의 메시지가 올바르게 출력되는지 확인
3. **에러 감지**: 예상치 못한 출력이나 에러 메시지 감지

## 결론

표준 출력 캡처는 다음과 같은 상황에서 유용합니다:

### ✅ 적합한 사용 사례
- **단위 테스트**: 함수 출력 검증
- **통합 테스트**: 전체 프로그램 흐름 검증
- **디버깅**: 예상치 못한 출력 감지
- **로깅 분석**: 프로그램의 출력 패턴 분석

### ❌ 피해야 할 경우
- **프로덕션 코드**: 성능과 안정성에 영향
- **멀티스레드**: 동기화 문제 발생 가능
- **장기 실행**: 메모리 사용량 증가

FFMpegRuntime 테스트에서의 사용은 매우 적절하며, 테스트의 신뢰성과 자동화를 크게 향상시키는 효과적인 방법입니다.