#include "Token.h"
#include <iostream>
Token::Token(const TokenType type, const std::string &lexeme, const Literal& literal, const unsigned int line): type(type), lexeme(lexeme), literal(literal), line(line) {}

Token::~Token() {}

std::string Token::toString() const {
  return std::visit(
    []<typename T>(T&& arg) -> std::string {
      using U = std::decay_t<T>;
      if constexpr (std::is_same_v<U, std::monostate>) {
        return "nil";
      }
#ifdef NUMBER_USE_INT64_VARIANT
      else if constexpr (std::is_same_v<U, Number>) {
        return arg.asString();
      }
#else // NUMBER_USE_INT64_VARIANT
      else if constexpr (std::is_same_v<U, double>) {
        return std::to_string(arg);
      }
#endif // NUMBER_USE_INT64_VARIANT
      else if constexpr (std::is_same_v<U, std::string>) {
        return arg;
      } else { // std::is_same_v<T, bool>
        return arg ? "true" : "false";
      }
    },
    literal
    );
}


std::ostream& operator<<(std::ostream& os, const Token &t) {
  os << t.type << " " << t.lexeme << " " << t.toString() << " " << t.line;
  return os;
}
