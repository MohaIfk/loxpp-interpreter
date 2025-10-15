#pragma once
#include "Token.h"
#include "TokenType.hpp"
#include <iostream>

namespace Utils {
  void report_error(int line_number, const std::string& where, const std::string& message);

  void error(const Token &token, const std::string& message);
  void error(int line_number, const std::string& message);

  inline bool is_digit(const char c) {
    return c >= '0' && c <= '9';
  };

  inline bool is_alpha(const char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
            c == '_';
  }

  inline bool is_alphaNumeric(const char c) {
    return is_alpha(c) || is_digit(c);
  }
};
