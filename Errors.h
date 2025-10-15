#pragma once

namespace Interpreter {
  class RuntimeError final : public std::runtime_error {
  public:
    Token token;
    using std::runtime_error::runtime_error;

    RuntimeError(const Token &token, const std::string &message) : std::runtime_error(message), token(token) {};
  };
}

namespace Parser {
  class ParseError: std::runtime_error {
  public:
    using std::runtime_error::runtime_error;

    ParseError() : std::runtime_error("Parse error") {};
  };
}