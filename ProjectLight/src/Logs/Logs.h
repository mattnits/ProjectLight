#pragma once
#include <string>

enum Verbosity {
	Data,
	Info,
	Warning,
	Error,
};

class Logs {
	public:
		static void CreateLog(std::string msg, Verbosity verb = Data);
};