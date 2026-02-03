#pragma once
#include <iostream>
#include <filesystem>
namespace fs = std::filesystem;

const std::string PROJECT_PATH = fs::current_path().generic_string();