#pragma once
#include <iostream>

namespace Utils {
  void report_error(int line_number, const std::string& where, const std::string& message);

  void error(int line_number, const std::string& message);
};
