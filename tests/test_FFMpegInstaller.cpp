// ffmpeg-runtime 라이브러리 테스트 파일
// Google Test 및 Google Mock을 사용하는 테스트

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <string>
#include <unistd.h>
#include <pwd.h>
#include <sys/stat.h>

// 테스트할 클래스 헤더
#include "../src/FFMpegInstaller.hpp"

// FFMpegRuntime::install() 메서드 테스트 픽스처
class FFMpegInstallerTest : public ::testing::Test
{
protected:
    FFMpegInstaller *runtime;

    void SetUp() override
    {
        runtime = new FFMpegInstaller();
    }

    void TearDown() override
    {
        delete runtime;
    }
};

// FFMpegRuntime::install() 메서드 테스트

// 기본 설치 테스트 - 실제 설치는 하지 않고 메서드가 정상적으로 실행되는지 확인
TEST_F(FFMpegInstallerTest, InstallMethodCanBeCalled)
{
    // install() 메서드가 예외 없이 호출되는지 확인
    EXPECT_NO_THROW({
        runtime->install();
    });
}

// install() 메서드가 콘솔 출력을 하는지 확인하는 테스트
TEST_F(FFMpegInstallerTest, InstallMethodProducesOutput)
{
    // 출력을 캡처하기 위해 stringstream을 사용
    std::stringstream buffer;
    std::streambuf *oldCout = std::cout.rdbuf(buffer.rdbuf());

    // install() 메서드 호출
    runtime->install();

    // 출력을 복원
    std::cout.rdbuf(oldCout);

    // 출력이 비어있지 않은지 확인
    std::string output = buffer.str();
    EXPECT_FALSE(output.empty());

    // FFmpeg 설치 관련 메시지가 포함되어 있는지 확인
    EXPECT_TRUE(output.find("Checking if FFmpeg is installed") != std::string::npos ||
                output.find("FFmpeg is already installed") != std::string::npos ||
                output.find("FFmpeg is not installed") != std::string::npos);
}

// main 함수 - Google Test 실행
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}