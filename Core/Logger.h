#pragma once
#include <string>
#include <string_view>
#include <fstream>
#include <filesystem>
#include <expected>

namespace Enceladus
{
	class Logger
	{
	public:
		Logger() = default;

		std::expected<void, std::string> Initialize(const std::filesystem::path& logFilePath);

		using FailureHandler = void (*)(const char* message);
		void SetFailureHandler(FailureHandler handler);
		void LogInfo(std::string_view message);
		void LogWarning(std::string_view message);
		void LogError(std::string_view message);

	private:
		void Log(std::string_view level, std::string_view message);
		void ReportFailure(const char* message);

	private: 
		std::ofstream m_logFile;
		FailureHandler m_failureHandler{ nullptr };
		bool m_failureReported{ false };
	};
}