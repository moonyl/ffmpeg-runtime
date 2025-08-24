#pragma once
// FFmpeg 명령어 실행 담당 클래스 헤더 파일
// 단일 책임: FFmpeg 명령어 실행

#include <string>

class FFMpegInstaller; // 전방 선언

class FFMpegExecutor
{
public:
    FFMpegExecutor();
    ~FFMpegExecutor();
    void execute(const std::string &parameter);

private:
    FFMpegInstaller *installer;
};