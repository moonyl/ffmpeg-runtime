# curl 주요 옵션 사용법: -L과 -o

## 개요

`curl`은 명령줄에서 URL을 통해 데이터를 전송하는 강력한 도구입니다. FFMpegRuntime에서는 FFmpeg 바이너리를 다운로드하는 데 사용되며, 특히 `-L` (follow redirect)와 `-o` (output file) 옵션이 중요합니다.

## 주요 옵션 설명

### -L 옵션 (Follow Redirect)

#### 기능
HTTP 리다이렉트(301, 302 등)를 자동으로 따라갑니다.

#### 사용법
```bash
curl -L [URL]
```

#### FFMpegRuntime 예시
```cpp
// FFMpegRuntime.cpp:52
std::string downloadCommand = "curl -L -o \"" + ffmpegTarPath + "\" https://github.com/BtbN/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-linux64-lgpl.tar.xz";
```

#### 왜 필요한가?
- GitHub와 같은 사이트는 종종 리다이렉트를 사용
- 다운로드 링크가 변경될 때 자동으로 새로운 위치로 이동
- `latest` 버전 다운로드 시 필수적

#### 사용 예시
```bash
# 리다이렉트 없는 경우 (실패 가능)
curl https://github.com/user/repo/releases/latest/download/file.zip
# → 리다이렉트로 인해 실패할 수 있음

# -L 옵션 사용 (성공)
curl -L https://github.com/user/repo/releases/latest/download/file.zip
# → 리다이렉트를 따라가서 실제 파일 다운로드
```

### -o 옵션 (Output File)

#### 기능
다운로드한 데이터를 지정한 파일에 저장합니다.

#### 사용법
```bash
curl -o [파일명] [URL]
curl -o /path/to/save/file.zip https://example.com/file.zip
```

#### FFMpegRuntime 예시
```cpp
// 변수들
std::string downloadPath = homePath + "/Downloads";
std::string ffmpegTarPath = downloadPath + "/ffmpeg-master-latest-linux64-lgpl.tar.xz";

// curl 명령어 구성
std::string downloadCommand = "curl -L -o \"" + ffmpegTarPath + "\" https://...";
```

#### 파일명 지정 방식
```bash
# 1. 절대 경로
curl -o /home/user/Downloads/ffmpeg.tar.xz URL

# 2. 상대 경로
curl -o ./downloads/ffmpeg.tar.xz URL

# 3. 파일명만 (현재 디렉토리에 저장)
curl -o ffmpeg.tar.xz URL
```

## 결합 사용

### 기본 패턴
```bash
curl -L -o [파일명] [URL]
```

### FFMpegRuntime에서의 실제 사용
```cpp
// 1. 다운로드 디렉토리 생성
std::filesystem::create_directories(downloadPath);

// 2. curl 명령어 구성
std::string downloadCommand = "curl -L -o \"" + ffmpegTarPath + "\" " + downloadUrl;

// 3. 명령어 실행
int downloadResult = system(downloadCommand.c_str());
```

## 추가 유용한 옵션들

### -s 옵션 (Silent)
```bash
curl -s -L -o file.zip URL  # 진행 상황 표시 안 함
```

### -# 옵션 (Progress Bar)
```bash
curl -# -L -o file.zip URL  # 진행률 바 표시
```

### -C 옵션 (Resume)
```bash
curl -C - -L -o file.zip URL  # 중단된 다운로드 재개
```

### -I 옵션 (Header Only)
```bash
curl -I URL  # 헤더 정보만 가져옴
```

## 에러 처리

### 일반적인 에러 상황
```bash
# 1. 네트워크 연결 실패
curl: (6) Could not resolve host

# 2. 파일 권한 부족
curl: (23) Failed writing body

# 3. 디스크 공간 부족
curl: (23) Failed writing body
```

### FFMpegRuntime에서의 에러 처리
```cpp
int downloadResult = system(downloadCommand.c_str());

if (downloadResult != 0) {
    std::cerr << "Failed to download FFmpeg. Please check your internet connection." << std::endl;
    return;
}
```

## 보안 고려사항

### HTTPS 사용 권장
```bash
# 안전함
curl -L -o file.zip https://secure.example.com/file.zip

# 위험함 (평문 전송)
curl -L -o file.zip http://example.com/file.zip
```

### 파일 덮어쓰기 주의
```bash
# 기존 파일을 덮어씀
curl -L -o existing-file.zip URL
```

## 대안 도구들

### wget
```bash
wget -O file.zip URL
```

### aria2
```bash
aria2c -o file.zip URL
```

## 결론

FFMpegRuntime에서 사용된 `curl -L -o` 패턴은 다음과 같은 이유로 적합합니다:

1. **신뢰성**: `-L` 옵션으로 리다이렉트 자동 처리
2. **유연성**: `-o` 옵션으로 저장 위치 자유롭게 지정
3. **호환성**: 대부분의 Linux 시스템에 기본 설치
4. **단순성**: 직관적인 명령어 구조

이 두 옵션의 조합은 안정적이고 예측 가능한 파일 다운로드를 구현하는 데 효과적입니다.