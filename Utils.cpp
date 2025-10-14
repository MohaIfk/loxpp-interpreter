#include "Utils.h"
#include <iostream>

void Utils::report_error(const int line_number, const std::string& where, const std::string& message) {
  std::cerr << "[Line " << line_number << "] Error" << (where.empty() ? "" : " ") << where << ": " << message << std::endl;
}

void Utils::error(const int line_number, const std::string& message) {
  report_error(line_number, "", message);
}