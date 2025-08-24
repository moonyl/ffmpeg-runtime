#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "FFMpegExecutor.hpp"

// FFMpegExecutor 클래스 테스트
class FFMpegExecutorTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        executor = new FFMpegExecutor();
    }

    void TearDown() override
    {
        delete executor;
    }

    FFMpegExecutor *executor;
};

// 빈 파라미터로 execute 호출 시 에러 처리 테스트
TEST_F(FFMpegExecutorTest, ExecuteWithEmptyParameter)
{
    // 빈 파라미터로 실행 - 에러 없이 리턴되어야 함
    testing::internal::CaptureStderr();
    executor->execute("");
    std::string captured = testing::internal::GetCapturedStderr();

    // 에러 메시지가 출력되는지 확인
    EXPECT_TRUE(captured.find("Error: Empty FFmpeg command parameter") != std::string::npos);
}

// 유효한 FFmpeg 명령어 실행 테스트
TEST_F(FFMpegExecutorTest, ExecuteValidFFmpegCommand)
{
    // 간단한 FFmpeg 버전 확인 명령어 실행
    testing::internal::CaptureStdout();
    executor->execute("-version");
    std::string captured = testing::internal::GetCapturedStdout();

    // FFmpeg 버전 정보가 출력되는지 확인
    EXPECT_TRUE(captured.find("ffmpeg version") != std::string::npos ||
                captured.find("FFmpeg") != std::string::npos);
}

// 잘못된 FFmpeg 명령어 실행 테스트
TEST_F(FFMpegExecutorTest, ExecuteInvalidFFmpegCommand)
{
    // 존재하지 않는 옵션으로 실행
    testing::internal::CaptureStderr();
    executor->execute("--invalid-option-that-does-not-exist");
    std::string captured = testing::internal::GetCapturedStderr();

    // 에러 메시지가 출력되는지 확인
    EXPECT_TRUE(captured.find("Error:") != std::string::npos ||
                captured.find("failed") != std::string::npos);
}