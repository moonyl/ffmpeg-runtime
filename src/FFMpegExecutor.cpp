// FFmpeg 명령어 실행 담당 클래스 구현 파일
// 단일 책임: FFmpeg 명령어 실행 기능

#include "FFMpegExecutor.hpp"
#include "FFMpegInstaller.hpp"
#include <iostream>
#include <cstdlib>
#include <string>

// FFMpegExecutor 클래스 구현
FFMpegExecutor::FFMpegExecutor() : installer(new FFMpegInstaller()) {}

FFMpegExecutor::~FFMpegExecutor()
{
    delete installer;
}

void FFMpegExecutor::execute(const std::string &parameter)
{
    // parameter는 ffmpeg을 실행할 때의 파라메터만을 의미한다.
    // 그러므로 system을 실행할 때는 ffmpeg + parameter 형태로 실행해야 한다.
    // ffmpeg 이 실행되지 않을 수도 있으므로, install() 함수를 먼저 호출하여 ffmpeg 가 항상 실행될 수 있도록 보장한다.

    if (parameter.empty())
    {
        std::cerr << "Error: Empty FFmpeg command parameter" << std::endl;
        return;
    }

    // FFmpeg 설치 상태 확인 및 자동 설치
    std::cout << "Checking FFmpeg installation status..." << std::endl;
    installer->install();

    // FFmpeg 명령어 구성
    std::string ffmpegCommand = "ffmpeg " + parameter;
    std::cout << "Executing FFmpeg command: " << ffmpegCommand << std::endl;

    // FFmpeg 명령어 실행
    int result = system(ffmpegCommand.c_str());

    if (result == 0)
    {
        std::cout << "FFmpeg command executed successfully." << std::endl;
    }
    else
    {
        std::cerr << "Error: FFmpeg command failed with exit code " << result << std::endl;
        std::cerr << "Command: " << ffmpegCommand << std::endl;
    }
}