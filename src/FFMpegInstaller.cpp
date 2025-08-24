// FFmpeg 설치 담당 클래스 구현 파일
// 단일 책임: FFmpeg 자동 설치 기능

#include "FFMpegInstaller.hpp"
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <filesystem>
#include <unistd.h>
#include <pwd.h>
#include <sys/stat.h>

void FFMpegInstaller::install()
{
    // ffmpeg 이 설치되어 있는지 확인한다.
    std::cout << "Checking if FFmpeg is installed..." << std::endl;

    // ffmpeg -version 명령어 실행하여 설치 상태 확인
    int result = system("ffmpeg -version > /dev/null 2>&1");

    if (result == 0)
    {
        std::cout << "FFmpeg is already installed." << std::endl;
        return;
    }

    std::cout << "FFmpeg is not installed. Starting automatic installation..." << std::endl;

    // 사용자 홈 디렉토리 경로 가져오기
    const char *homeDir = getenv("HOME");
    if (!homeDir)
    {
        struct passwd *pw = getpwuid(getuid());
        homeDir = pw->pw_dir;
    }

    std::string homePath = homeDir;
    std::string binPath = homePath + "/.local/bin"; // XDG Base Directory 표준에 따른 경로
    std::string downloadPath = homePath + "/Downloads";
    std::string ffmpegTarPath = downloadPath + "/ffmpeg-master-latest-linux64-lgpl.tar.xz";
    std::string ffmpegExtractPath = downloadPath + "/ffmpeg-master-latest-linux64-lgpl";

    try
    {
        // 1. 다운로드 디렉토리 생성
        std::filesystem::create_directories(downloadPath);
        std::cout << "Created download directory: " << downloadPath << std::endl;

        // 2. FFmpeg 다운로드
        std::cout << "Downloading FFmpeg..." << std::endl;
        std::string downloadCommand = "curl -L -o \"" + ffmpegTarPath + "\" https://github.com/BtbN/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-linux64-lgpl.tar.xz";
        int downloadResult = system(downloadCommand.c_str());

        if (downloadResult != 0)
        {
            std::cerr << "Failed to download FFmpeg. Please check your internet connection." << std::endl;
            return;
        }
        std::cout << "FFmpeg downloaded successfully." << std::endl;

        // 3. 압축 해제
        std::cout << "Extracting FFmpeg..." << std::endl;
        std::string extractCommand = "tar -xf \"" + ffmpegTarPath + "\" -C \"" + downloadPath + "\"";
        int extractResult = system(extractCommand.c_str());

        if (extractResult != 0)
        {
            std::cerr << "Failed to extract FFmpeg archive." << std::endl;
            return;
        }
        std::cout << "FFmpeg extracted successfully." << std::endl;

        // 4. bin 디렉토리 생성
        std::filesystem::create_directories(binPath);
        std::cout << "Created bin directory: " << binPath << std::endl;

        // 5. FFmpeg 바이너리 복사
        std::cout << "Installing FFmpeg binaries..." << std::endl;
        std::string copyCommand = "cp \"" + ffmpegExtractPath + "/bin/ffmpeg\" \"" + binPath + "/ffmpeg\" && cp \"" + ffmpegExtractPath + "/bin/ffprobe\" \"" + binPath + "/ffprobe\"";
        int copyResult = system(copyCommand.c_str());

        if (copyResult != 0)
        {
            std::cerr << "Failed to copy FFmpeg binaries." << std::endl;
            return;
        }

        // 실행 권한 부여
        std::string chmodCommand = "chmod +x \"" + binPath + "/ffmpeg\" \"" + binPath + "/ffprobe\"";
        system(chmodCommand.c_str());
        std::cout << "FFmpeg binaries installed successfully." << std::endl;

        // 6. PATH 설정 확인 및 추가
        std::cout << "Checking PATH configuration..." << std::endl;
        std::string currentPath = getenv("PATH");
        bool pathExists = currentPath.find(binPath) != std::string::npos;

        if (!pathExists)
        {
            std::cout << "Adding " << binPath << " to PATH..." << std::endl;

            // .bashrc 파일에 PATH 추가
            std::string bashrcPath = homePath + "/.bashrc";
            std::ofstream bashrcFile(bashrcPath, std::ios::app);
            if (bashrcFile.is_open())
            {
                bashrcFile << "\n# Added by ffmpeg-runtime" << std::endl;
                bashrcFile << "export PATH=\"$PATH:" << binPath << "\"" << std::endl;
                bashrcFile.close();
                std::cout << "Added PATH configuration to ~/.bashrc" << std::endl;
            }
            else
            {
                std::cerr << "Failed to update ~/.bashrc" << std::endl;
            }

            // .zshrc 파일에도 추가 (zsh 사용자용)
            std::string zshrcPath = homePath + "/.zshrc";
            std::ofstream zshrcFile(zshrcPath, std::ios::app);
            if (zshrcFile.is_open())
            {
                zshrcFile << "\n# Added by ffmpeg-runtime" << std::endl;
                zshrcFile << "export PATH=\"$PATH:" << binPath << "\"" << std::endl;
                zshrcFile.close();
                std::cout << "Added PATH configuration to ~/.zshrc" << std::endl;
            }
        }
        else
        {
            std::cout << "PATH already contains " << binPath << std::endl;
        }

        // 7. 사용자 안내 메시지 출력
        std::cout << "\n=== FFmpeg Installation Complete ===" << std::endl;
        std::cout << "FFmpeg has been installed to: " << binPath << std::endl;
        std::cout << "To use FFmpeg immediately, run: export PATH=\"$PATH:" << binPath << "\"" << std::endl;
        std::cout << "Or restart your terminal to load the new PATH configuration." << std::endl;
        std::cout << "\nYou can verify the installation by running: ffmpeg -version" << std::endl;

        // 임시 파일 정리
        std::cout << "Cleaning up temporary files..." << std::endl;
        std::filesystem::remove_all(ffmpegExtractPath);
        std::filesystem::remove(ffmpegTarPath);
        std::cout << "Installation completed successfully!" << std::endl;
    }
    catch (const std::filesystem::filesystem_error &e)
    {
        std::cerr << "Filesystem error: " << e.what() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error during installation: " << e.what() << std::endl;
    }
}