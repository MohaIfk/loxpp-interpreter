#include "Utils.h"

void Utils::report_error(const int line_number, const std::string& where, const std::string& message) {
  std::cerr << "[Line " << line_number << "] Error" << (where.empty() ? "" : " ") << where << ": " << message << std::endl;
}

void Utils::error(const Token &token, const std::string& message) {
  if (token.type == TokenType::END_OF_FILE) {
    report_error(token.line, " at end", message);
    return;
  }
  report_error(token.line, " at '" + token.lexeme + "'", message);
}

void Utils::error(const int line_number, const std::string& message) {
  report_error(line_number, "", message);
}