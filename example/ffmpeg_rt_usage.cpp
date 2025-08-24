// FFmpegInstall 라이브러리 기본 사용 예제
// 이 파일은 빈껍데기 예제로, 실제 FFmpeg 설치 기능은 포함되지 않습니다.

#include <iostream>
#include <FFMpegInstaller.hpp>

int main(int /*argc*/, char * /*argv*/[])
{
    std::cout << "FFmpeg Runtime Example - Basic Usage" << std::endl;
    std::cout << "This example demonstrates FFmpeg installation checking functionality." << std::endl;

    FFMpegInstaller ffmpeg;
    ffmpeg.install();

    std::cout << "Example completed successfully!" << std::endl;
    return 0;
}