#include "pch.h"
#include "Logger.h"
#include <cstdio>
#include <format>

namespace Enceladus
{
	std::expected<void, std::string> Logger::Initialize(const std::filesystem::path& logFilePath)
	{
		if (m_logFile.is_open())
		{
			return std::unexpected("Logger is already initialized.");
		}

		const auto directory = logFilePath.parent_path();

		if (!directory.empty())
		{
			std::error_code errorCode;
			std::filesystem::create_directories(directory, errorCode);

			if (errorCode)
			{
				return std::unexpected(std::format("Failed to create log directory: {}. Error: {}", directory.string(), errorCode.message()));
			}
		}

		m_logFile.clear();
		m_logFile.open(logFilePath, std::ios::out | std::ios::app);

		if (!m_logFile)
		{
			return std::unexpected(std::format("Failed to open log file: {}", logFilePath.string()));
		}

		m_failureReported = false;
		return {};
	}

	void Logger::SetFailureHandler(FailureHandler handler)
	{
		m_failureHandler = handler;
	}

	void Logger::LogInfo(const std::string_view message)
	{
		Log("INFO", message);
	}

	void Logger::LogWarning(const std::string_view message)
	{
		Log("WARNING", message);
	}

	void Logger::LogError(const std::string_view message)
	{
		Log("ERROR", message);
	}

	void Logger::Log(const std::string_view level, const std::string_view message)
	{
		if (!m_logFile.is_open())
		{
			ReportFailure("The log file is not open.");
			return;
		}

		const std::string logMessage = std::format("[{}] {}\n", level, message);

		m_logFile << logMessage;
		m_logFile.flush();
		if (!m_logFile)
		{
			ReportFailure("Failed to write to the log file.");
		}
	}

	void Logger::ReportFailure(const char* message)
	{
		if (m_failureReported)
		{
			return;
		}

		m_failureReported = true;
		if (m_failureHandler)
		{
			m_failureHandler(message);
		}
		else
		{
			std::fputs(message, stderr);
			std::fputc('\n', stderr);
		}
	}
}
