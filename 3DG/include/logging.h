#pragma once
#include <print>
#include <string>
#include <string_view>

enum class LogLevel {
	info,
	warning,
	error
};

inline void log_message(LogLevel level, std::string_view message) {
	std::string level_tag{};
	switch (level) {
	case (LogLevel::info):		level_tag = "[\033[32mInfo\033[39m]"; 		break;
	case (LogLevel::warning):	level_tag = "[\033[33mWarning\033[39m]"; 	break;
	case (LogLevel::error):		level_tag = "[\033[31mError\033[39m]"; 		break;
	}
	std::println("{}: {}", level_tag, message);
}
