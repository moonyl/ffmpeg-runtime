# rdbuf() 다양한 사용 예시 가이드

## 개요

`rdbuf()`는 C++ 스트림에서 스트림 버퍼를 교체하거나 가져오는 데 사용되는 핵심 함수입니다. 이 함수를 활용하면 스트림의 입출력 대상을 동적으로 변경할 수 있어, 테스트, 로깅, 데이터 리다이렉션 등 다양한 목적으로 사용할 수 있습니다.

## 1. 표준 출력 캡처 (cout)

### 기본 예시
```cpp
#include <iostream>
#include <sstream>

void captureCout() {
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf(buffer.rdbuf());

    std::cout << "Hello, World!" << std::endl;

    std::cout.rdbuf(oldCout);  // 복원

    std::string output = buffer.str();
    std::cout << "Captured: " << output << std::endl;
}
```

### RAII 패턴 적용
```cpp
class CoutCapture {
    std::stringstream buffer_;
    std::streambuf* oldCout_;
public:
    CoutCapture() : oldCout_(std::cout.rdbuf(buffer_.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(oldCout_); }
    std::string getOutput() const { return buffer_.str(); }
};

void testWithRAII() {
    CoutCapture capture;
    std::cout << "Testing RAII pattern" << std::endl;
    std::string result = capture.getOutput();  // 자동으로 복원됨
}
```

## 2. 표준 입력 캡처 (cin)

### 입력 스트림 리다이렉션
```cpp
#include <iostream>
#include <sstream>

void simulateUserInput() {
    std::stringstream input("John\n25\n");
    std::streambuf* oldCin = std::cin.rdbuf(input.rdbuf());

    std::string name;
    int age;

    std::cout << "Enter name: ";
    std::cin >> name;

    std::cout << "Enter age: ";
    std::cin >> age;

    std::cin.rdbuf(oldCin);  // 복원

    std::cout << "Name: " << name << ", Age: " << age << std::endl;
}
```

### 파일로부터 입력 읽기
```cpp
#include <iostream>
#include <fstream>

void readFromFile() {
    std::ifstream inputFile("input.txt");
    if (!inputFile) {
        std::cerr << "Cannot open input file" << std::endl;
        return;
    }

    std::streambuf* oldCin = std::cin.rdbuf(inputFile.rdbuf());

    std::string line;
    while (std::getline(std::cin, line)) {
        std::cout << "Read: " << line << std::endl;
    }

    std::cin.rdbuf(oldCin);
}
```

## 3. 표준 에러 스트림 (cerr)

### 에러 출력 캡처
```cpp
#include <iostream>
#include <sstream>

void captureCerr() {
    std::stringstream errorBuffer;
    std::streambuf* oldCerr = std::cerr.rdbuf(errorBuffer.rdbuf());

    std::cerr << "Error occurred!" << std::endl;

    std::cerr.rdbuf(oldCerr);

    std::string errorOutput = errorBuffer.str();
    std::cout << "Error message: " << errorOutput << std::endl;
}
```

### 에러와 일반 출력을 분리해서 캡처
```cpp
class StreamCapture {
    std::stringstream coutBuffer_, cerrBuffer_;
    std::streambuf* oldCout_, *oldCerr_;
public:
    StreamCapture()
        : oldCout_(std::cout.rdbuf(coutBuffer_.rdbuf()))
        , oldCerr_(std::cerr.rdbuf(cerrBuffer_.rdbuf()))
    {}

    ~StreamCapture() {
        std::cout.rdbuf(oldCout_);
        std::cerr.rdbuf(oldCerr_);
    }

    std::string getCout() const { return coutBuffer_.str(); }
    std::string getCerr() const { return cerrBuffer_.str(); }
};

void testSeparateCapture() {
    StreamCapture capture;

    std::cout << "Normal output" << std::endl;
    std::cerr << "Error output" << std::endl;

    std::cout << "Cout: " << capture.getCout() << std::endl;
    std::cout << "Cerr: " << capture.getCerr() << std::endl;
}
```

## 4. 파일 스트림 활용

### 파일로 출력 리다이렉션
```cpp
#include <iostream>
#include <fstream>

void redirectToFile() {
    std::ofstream logFile("application.log");
    std::streambuf* oldCout = std::cout.rdbuf(logFile.rdbuf());

    std::cout << "This goes to file" << std::endl;

    std::cout.rdbuf(oldCout);  // 파일로 복원
    logFile.close();
}
```

### 파일에서 읽기
```cpp
#include <iostream>
#include <fstream>

void readFromFileStream() {
    std::ifstream dataFile("data.txt");
    std::streambuf* oldCin = std::cin.rdbuf(dataFile.rdbuf());

    std::string input;
    while (std::cin >> input) {
        std::cout << "Processing: " << input << std::endl;
    }

    std::cin.rdbuf(oldCin);
}
```

## 5. 스트림 체이닝

### 다중 리다이렉션
```cpp
#include <iostream>
#include <sstream>
#include <fstream>

void chainStreams() {
    // 1. stringstream으로 캡처
    std::stringstream buffer1;
    std::streambuf* oldCout = std::cout.rdbuf(buffer1.rdbuf());

    std::cout << "First message" << std::endl;

    // 2. 파일로 리다이렉션
    std::ofstream logFile("temp.log");
    std::cout.rdbuf(logFile.rdbuf());

    std::cout << "Second message" << std::endl;

    // 3. 원래대로 복원
    std::cout.rdbuf(oldCout);
    logFile.close();

    std::cout << "Captured: " << buffer1.str() << std::endl;
}
```

## 6. 커스텀 스트림 버퍼

### 필터링 스트림 버퍼
```cpp
#include <iostream>
#include <streambuf>
#include <string>

class FilteringStreambuf : public std::streambuf {
    std::streambuf* target_;
    std::string filterWord_;
    std::string buffer_;

protected:
    int overflow(int c) override {
        if (c != EOF) {
            char ch = static_cast<char>(c);
            buffer_ += ch;

            // 필터링: "ERROR" 단어 필터링
            if (buffer_.find(filterWord_) != std::string::npos) {
                buffer_.clear();  // 필터링된 내용 버리기
                return c;
            }

            if (ch == '\n') {
                target_->sputn(buffer_.c_str(), buffer_.size());
                buffer_.clear();
            }
        }
        return c;
    }

public:
    FilteringStreambuf(std::streambuf* target, const std::string& filterWord)
        : target_(target), filterWord_(filterWord) {}
};

void testCustomStreambuf() {
    FilteringStreambuf filter(std::cout.rdbuf(), "ERROR");
    std::streambuf* oldCout = std::cout.rdbuf(&filter);

    std::cout << "Normal message" << std::endl;
    std::cout << "ERROR: This will be filtered" << std::endl;
    std::cout << "Another normal message" << std::endl;

    std::cout.rdbuf(oldCout);
}
```

## 7. 로깅 시스템 구현

### 간단한 로거
```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>

class Logger {
    std::ofstream logFile_;
    std::stringstream logBuffer_;
    std::streambuf* oldCout_;

public:
    Logger(const std::string& filename) : logFile_(filename) {
        oldCout_ = std::cout.rdbuf(logBuffer_.rdbuf());
    }

    ~Logger() {
        std::cout.rdbuf(oldCout_);
        flush();
        logFile_.close();
    }

    void flush() {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);

        logFile_ << std::put_time(std::localtime(&time), "[%Y-%m-%d %H:%M:%S] ");
        logFile_ << logBuffer_.str();
        logBuffer_.str("");  // 버퍼 비우기
    }
};

void testLogger() {
    Logger logger("app.log");

    std::cout << "Application started" << std::endl;
    std::cout << "Processing data..." << std::endl;
    std::cout << "Application finished" << std::endl;

    // 소멸자에서 자동으로 로그 파일에 기록됨
}
```

## 8. 테스트 프레임워크에서의 활용

### Google Test에서의 적용
```cpp
#include <gtest/gtest.h>
#include <sstream>

class StreamCaptureTest : public ::testing::Test {
protected:
    std::stringstream coutBuffer_, cinBuffer_, cerrBuffer_;
    std::streambuf* oldCout_, *oldCin_, *oldCerr_;

    void SetUp() override {
        oldCout_ = std::cout.rdbuf(coutBuffer_.rdbuf());
        oldCin_ = std::cin.rdbuf(cinBuffer_.rdbuf());
        oldCerr_ = std::cerr.rdbuf(cerrBuffer_.rdbuf());
    }

    void TearDown() override {
        std::cout.rdbuf(oldCout_);
        std::cin.rdbuf(oldCin_);
        std::cerr.rdbuf(oldCerr_);
    }

    std::string getCout() const { return coutBuffer_.str(); }
    std::string getCerr() const { return cerrBuffer_.str(); }
};

TEST_F(StreamCaptureTest, TestFunctionOutput) {
    // 테스트할 함수
    functionThatPrints();

    // 출력 검증
    std::string output = getCout();
    EXPECT_TRUE(output.find("Expected message") != std::string::npos);
}
```

## 9. 멀티스레드 환경

### 스레드별 스트림 관리
```cpp
#include <iostream>
#include <sstream>
#include <thread>
#include <mutex>

class ThreadSafeStreamCapture {
    std::stringstream buffer_;
    std::mutex mutex_;
    std::streambuf* oldCout_;

public:
    ThreadSafeStreamCapture() : oldCout_(std::cout.rdbuf(buffer_.rdbuf())) {}
    ~ThreadSafeStreamCapture() { std::cout.rdbuf(oldCout_); }

    void write(const std::string& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        buffer_ << "[" << std::this_thread::get_id() << "] " << message << std::endl;
    }

    std::string getOutput() {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.str();
    }
};

void threadFunction(ThreadSafeStreamCapture& capture) {
    capture.write("Thread message");
}

void testMultithreaded() {
    ThreadSafeStreamCapture capture;

    std::thread t1(threadFunction, std::ref(capture));
    std::thread t2(threadFunction, std::ref(capture));

    t1.join();
    t2.join();

    std::cout << "Captured output:\n" << capture.getOutput() << std::endl;
}
```

## 10. 실전 활용 예시

### 콘솔 애플리케이션 테스트
```cpp
#include <iostream>
#include <sstream>
#include <string>

void interactiveFunction() {
    std::string name;
    int age;

    std::cout << "Enter your name: ";
    std::cin >> name;

    std::cout << "Enter your age: ";
    std::cin >> age;

    std::cout << "Hello, " << name << "! You are " << age << " years old." << std::endl;
}

void testInteractiveFunction() {
    // 입력 시뮬레이션
    std::stringstream input("Alice\n30\n");
    std::streambuf* oldCin = std::cin.rdbuf(input.rdbuf());

    // 출력 캡처
    std::stringstream output;
    std::streambuf* oldCout = std::cout.rdbuf(output.rdbuf());

    // 함수 실행
    interactiveFunction();

    // 복원
    std::cin.rdbuf(oldCin);
    std::cout.rdbuf(oldCout);

    // 결과 검증
    std::string result = output.str();
    std::cout << "Test result:\n" << result << std::endl;
}
```

## 주의사항

### 1. 예외 안전성
```cpp
// 잘못된 예시
std::streambuf* old = std::cout.rdbuf(newBuffer.rdbuf());
dangerousFunction();  // 예외 발생 시 복원되지 않음
std::cout.rdbuf(old);  // 실행되지 않을 수 있음
```

### 2. RAII 패턴 사용
```cpp
// 올바른 예시
class StreamGuard {
    std::streambuf* old_;
    std::streambuf* new_;
public:
    StreamGuard(std::streambuf* newBuf) : new_(newBuf) {
        old_ = std::cout.rdbuf(new_);
    }
    ~StreamGuard() { std::cout.rdbuf(old_); }
};
```

### 3. 플러시 고려
```cpp
// 버퍼링된 출력은 즉시 반영되지 않을 수 있음
std::cout << "Message";
std::cout.flush();  // 명시적 플러시 필요
```

## 결론

`rdbuf()`는 C++ 스트림을 유연하게 제어할 수 있는 강력한 도구입니다:

### ✅ 주요 활용 분야
- **테스트 자동화**: 출력/입력 캡처 및 검증
- **로깅 시스템**: 다양한 대상으로의 출력 리다이렉션
- **데이터 필터링**: 커스텀 스트림 버퍼로 데이터 가공
- **디버깅**: 프로그램 흐름 추적 및 분석

### 🎯 권장 패턴
1. **RAII 패턴**: 예외 안전성 확보
2. **스마트 포인터**: 메모리 누수 방지
3. **뮤텍스**: 멀티스레드 환경 지원
4. **모듈화**: 재사용 가능한 캡처 클래스 설계

FFMpegRuntime 테스트에서 사용된 기본적인 패턴에서부터 고급 로깅 시스템까지, `rdbuf()`는 다양한 상황에서 유용하게 활용될 수 있습니다.