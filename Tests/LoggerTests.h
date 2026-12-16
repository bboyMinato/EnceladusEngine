#pragma once
#include "Logger.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <print>
#include <string>
#include <system_error>

namespace LoggerTests
{
	inline int failureCount = 0;
	inline std::string lastFailure;

	inline void RecordFailure(const char* message)
	{
		++failureCount;
		lastFailure = message;
	}

	inline int Run()
	{
		failureCount = 0;
		lastFailure.clear();

		std::error_code error;
		const auto base = std::filesystem::temp_directory_path(error);

		if (error)
		{
			std::print("Failed to find temporary directory: {}\n", error.message());

			return EXIT_FAILURE;
		}

		const auto directory = base / ("enceladus-logger-test-" +
			std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));

		if (!std::filesystem::create_directory(directory, error))
		{
			std::print("Failed to create test directory: {}\n", error.message());
			return EXIT_FAILURE;
		}

		const auto path = directory / "test.log";
		int result = EXIT_SUCCESS;
		{
			Enceladus::Logger logger;
			logger.SetFailureHandler(RecordFailure);
			logger.LogInfo("before initialization");
			logger.LogWarning("still not initialized");

			if (failureCount != 1 || lastFailure != "The log file is not open.")
			{
				std::print("Expected one notification for repeated log failures.\n");
				result = EXIT_FAILURE;
			}

			if (auto initialized = logger.Initialize(path); !initialized)
			{
				std::print("Failed to initialize logger: {}\n", initialized.error());
				result = EXIT_FAILURE;
			}
			else
			{
				logger.LogInfo("first");
				logger.LogWarning("second");
				logger.LogError("third");

				if (failureCount != 1)
				{
					std::print("Unexpected failure notification after initialization.\n");
					result = EXIT_FAILURE;
				}
			}
		}

		{
			std::ifstream input(path);
			const std::string contents{ std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>() };
			if (!input.is_open() || contents != "[INFO] first\n[WARNING] second\n[ERROR] third\n")
			{
				std::print("Unexpected logger output: {}\n", contents);
				result = EXIT_FAILURE;
			}
		}

		std::filesystem::remove(path, error);
		if (error)
		{
			std::print("Failed to remove test log: {}\n", error.message());
			result = EXIT_FAILURE;
		}

		std::filesystem::remove(directory, error);
		if (error)
		{
			std::print("Failed to remove test directory: {}\n", error.message());
			result = EXIT_FAILURE;
		}

		if (result == EXIT_SUCCESS)
		{
			std::print("Logger tests passed successfully.\n");
		}

		return result;
	}
}