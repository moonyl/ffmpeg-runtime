# std::filesystem 기본 기능 가이드

## 개요

`std::filesystem`은 C++17에서 도입된 표준 라이브러리로, 파일 시스템 작업을 위한 강력하고 안전한 인터페이스를 제공합니다. 플랫폼 독립적인 방식으로 파일과 디렉토리를 다룰 수 있게 해줍니다.

## 헤더와 네임스페이스

```cpp
#include <filesystem>
namespace fs = std::filesystem;
```

## 핵심 클래스

### path 클래스

#### 기능
파일이나 디렉토리의 경로를 표현하고 조작합니다.

#### 기본 사용법
```cpp
#include <filesystem>
namespace fs = std::filesystem;

fs::path filePath = "/home/user/file.txt";
fs::path dirPath = "/home/user/Documents";

// 경로 조합
fs::path fullPath = dirPath / "file.txt";  // /home/user/Documents/file.txt
```

#### FFMpegRuntime 예시
```cpp
// FFMpegRuntime.cpp:40-42
std::string downloadPath = homePath + "/Downloads";
std::string ffmpegTarPath = downloadPath + "/ffmpeg-master-latest-linux64-lgpl.tar.xz";
std::string ffmpegExtractPath = downloadPath + "/ffmpeg-master-latest-linux64-lgpl";
```

## 주요 함수들

### 1. 디렉토리 생성

#### create_directories()
중첩된 디렉토리를 한 번에 생성합니다.

```cpp
bool success = fs::create_directories("/path/to/create/directories");
```

**특징**:
- 중간 경로가 없어도 자동 생성
- 이미 존재하는 디렉토리는 무시
- 생성 성공 시 `true` 반환

**FFMpegRuntime 사용**:
```cpp
// FFMpegRuntime.cpp:47
std::filesystem::create_directories(downloadPath);
```

### 2. 파일/디렉토리 삭제

#### remove()
단일 파일이나 빈 디렉토리를 삭제합니다.

```cpp
bool success = fs::remove("file.txt");
```

#### remove_all()
디렉토리와 그 내용을 모두 삭제합니다.

```cpp
std::uintmax_t count = fs::remove_all("directory/");  // 삭제된 항목 수 반환
```

**FFMpegRuntime 사용**:
```cpp
// FFMpegRuntime.cpp:143-144
std::filesystem::remove_all(ffmpegExtractPath);
std::filesystem::remove(ffmpegTarPath);
```

### 3. 존재 여부 확인

#### exists()
파일이나 디렉토리가 존재하는지 확인합니다.

```cpp
bool fileExists = fs::exists("file.txt");
bool dirExists = fs::exists("directory/");
```

### 4. 타입 확인

#### is_directory()
경로가 디렉토리인지 확인합니다.

```cpp
bool isDir = fs::is_directory("/path/to/check");
```

#### is_regular_file()
경로가 일반 파일인지 확인합니다.

```cpp
bool isFile = fs::is_regular_file("/path/to/file");
```

### 5. 파일 정보

#### file_size()
파일의 크기를 바이트 단위로 반환합니다.

```cpp
std::uintmax_t size = fs::file_size("file.txt");
```

#### last_write_time()
파일의 마지막 수정 시간을 반환합니다.

```cpp
auto time = fs::last_write_time("file.txt");
```

### 6. 권한 설정

#### permissions()
파일 권한을 설정합니다.

```cpp
// 실행 권한 추가
fs::permissions("script.sh",
    fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec,
    fs::perm_options::add);
```

## 디렉토리 순회

### directory_iterator
디렉토리의 내용을 순회합니다.

```cpp
#include <iostream>

for (const auto& entry : fs::directory_iterator("/path/to/directory")) {
    std::cout << entry.path() << std::endl;

    if (entry.is_directory()) {
        std::cout << " (디렉토리)" << std::endl;
    } else if (entry.is_regular_file()) {
        std::cout << " (파일, 크기: " << entry.file_size() << "바이트)" << std::endl;
    }
}
```

### recursive_directory_iterator
하위 디렉토리까지 재귀적으로 순회합니다.

```cpp
for (const auto& entry : fs::recursive_directory_iterator("/path/to/directory")) {
    std::cout << entry.path() << std::endl;
}
```

## 파일 작업

### 1. 복사

#### copy()
파일이나 디렉토리를 복사합니다.

```cpp
// 파일 복사
fs::copy("source.txt", "destination.txt");

// 디렉토리 복사
fs::copy("source_dir", "destination_dir", fs::copy_options::recursive);
```

### 2. 이동/이름 변경

#### rename()
파일이나 디렉토리의 이름을 변경하거나 이동합니다.

```cpp
fs::rename("old_name.txt", "new_name.txt");
fs::rename("file.txt", "/new/path/file.txt");
```

### 3. 임시 파일

#### temp_directory_path()
시스템의 임시 디렉토리 경로를 반환합니다.

```cpp
fs::path tempDir = fs::temp_directory_path();  // 일반적으로 /tmp
```

## 경로 조작

### 경로 분해

```cpp
fs::path p = "/home/user/Documents/file.txt";

std::cout << "전체 경로: " << p << std::endl;
std::cout << "부모 디렉토리: " << p.parent_path() << std::endl;
std::cout << "파일명: " << p.filename() << std::endl;
std::cout << "확장자: " << p.extension() << std::endl;
std::cout << "확장자 제외 파일명: " << p.stem() << std::endl;
```

### 경로 정규화

```cpp
fs::path p = "/home/user/../user/./Documents/file.txt";
fs::path canonical = fs::canonical(p);  // /home/user/Documents/file.txt
```

## 에러 처리

### filesystem_error

파일 시스템 작업 중 발생하는 오류를 처리합니다.

```cpp
try {
    fs::create_directories("/path/to/create");
} catch (const fs::filesystem_error& e) {
    std::cerr << "파일 시스템 오류: " << e.what() << std::endl;
    std::cerr << "오류 코드: " << e.code() << std::endl;
}
```

**FFMpegRuntime 사용**:
```cpp
// FFMpegRuntime.cpp:147-150
try {
    // 파일 시스템 작업들
} catch (const std::filesystem::filesystem_error &e) {
    std::cerr << "Filesystem error: " << e.what() << std::endl;
}
```

## 플랫폼 독립성

### 경로 구분자
- **Unix/Linux**: `/`
- **Windows**: `\`
- **std::filesystem**: 자동 처리

```cpp
// 플랫폼 독립적인 경로 조합
fs::path p = fs::path("home") / "user" / "file.txt";
// Unix: "home/user/file.txt"
// Windows: "home\user\file.txt"
```

## 성능 고려사항

1. **대량 파일 작업**: `remove_all()`은 매우 효율적
2. **존재 확인**: `exists()`는 상대적으로 가벼운 작업
3. **디렉토리 순회**: 큰 디렉토리는 메모리 사용량 주의
4. **네트워크 파일 시스템**: 원격 파일 시스템은 느릴 수 있음

## FFMpegRuntime에서의 적용

FFMpegRuntime에서 std::filesystem의 사용 예시:

```cpp
#include <filesystem>

// 1. 디렉토리 생성
std::filesystem::create_directories(downloadPath);

// 2. 파일 존재 확인 (암시적)
std::filesystem::exists() // 직접 사용되지는 않지만 유용

// 3. 파일 삭제
std::filesystem::remove_all(ffmpegExtractPath);
std::filesystem::remove(ffmpegTarPath);
```

## 결론

`std::filesystem`은 다음과 같은 이유로 중요합니다:

1. **안전성**: 플랫폼별 차이점을 자동으로 처리
2. **표준화**: C++ 표준 라이브러리의 일부
3. **강력함**: 다양한 파일 시스템 작업을 하나의 인터페이스로 제공
4. **에러 처리**: 예외 기반의 일관된 에러 처리
5. **성능**: 효율적인 구현

FFMpegRuntime과 같은 시스템 유틸리티에서는 `std::filesystem`을 사용하여 플랫폼 독립적이고 안전한 파일 시스템 작업을 구현하는 것이 좋습니다.