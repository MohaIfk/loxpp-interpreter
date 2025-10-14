#include "Scanner.h"
#include "Utils.h"
#ifdef NUMBER_USE_INT64_VARIANT
#include "Number.hpp"
#endif // NUMBER_USE_INT64_VARIANT
#include <format>

Scanner::Scanner(const std::string &source): source(source) {
  keywords.insert({
    {"and",    TokenType::AND},
    {"class",  TokenType::CLASS},
    {"else",   TokenType::ELSE},
    {"false",  TokenType::FALSE},
    {"for",    TokenType::FOR},
    {"fun",    TokenType::FUN},
    {"if",     TokenType::IF},
    {"nil",    TokenType::NIL},
    {"or",     TokenType::OR},
    {"print",  TokenType::PRINT},
    {"return", TokenType::RETURN},
    {"super",  TokenType::SUPER},
    {"this",   TokenType::THIS},
    {"true",   TokenType::TRUE},
    {"var",    TokenType::VAR},
    {"while",  TokenType::WHILE}
  });
}

Scanner::~Scanner() {}

void Scanner::addToken(const TokenType tokenType) {
  addToken(tokenType, std::monostate{});
}

void Scanner::addToken(TokenType tokenType, Literal literal) {
  std::string text = source.substr(startPos, currentPos - startPos);
  tokens.push_back({tokenType, text, literal, line});
}

bool Scanner::isAtEnd() const {
  return currentPos >= source.size();
}

std::vector<Token>& Scanner::scanTokens() {
  while (!isAtEnd()) {
    startPos = currentPos;
    scanToken();
  }

  tokens.push_back(Token{TokenType::END_OF_FILE, "", std::monostate{}, line});
  return tokens;
}

void Scanner::scanToken() {
  switch (char c = advance()) {
    case '(' : addToken(TokenType::LEFT_PAREN); break;
    case ')' : addToken(TokenType::RIGHT_PAREN); break;
    case '{' : addToken(TokenType::LEFT_BRACE); break;
    case '}' : addToken(TokenType::RIGHT_BRACE); break;
    case ',' : addToken(TokenType::COMMA); break;
    case '.' : addToken(TokenType::DOT); break;
    case '-' : addToken(TokenType::MINUS); break;
    case '+' : addToken(TokenType::PLUS); break;
    case ';' : addToken(TokenType::SEMICOLON); break;
    case '*' : addToken(TokenType::STAR); break;
    case '!' : addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG); break;
    case '=' : addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
    case '<' : addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
    case '>' : addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;
    case '/' : if (match('/')) {while (peek() != '\n' && !isAtEnd()) advance();} else {if (match('*')) {comment();} else {addToken(TokenType::SLASH);}} break;
    case ' ':
    case '\r':
    case '\t': break;
    case '\n': line++; break;
    case '"' : string(); break;
    default:
      if (Utils::is_digit(c)) {
        number();
        break;
      }
      if (Utils::is_alpha(c)) {
        identifier();
        break;
      }
      Utils::error(line, std::format("Unexpected character: {}.", c));
      hadError = true;
      break;
  }
}

char Scanner::advance() {
  return source[currentPos++];
}

bool Scanner::match(const char expected) {
  if (isAtEnd()) return false;
  if (source[currentPos] != expected) return false;
  currentPos++;
  return true;
}

char Scanner::peek(const int i) const {
  if ((currentPos+i) >= source.size()) return '\0';
  return source[currentPos+i];
}

void Scanner::string() {
  while (peek() != '"' && !isAtEnd()) {
    if (peek() == '\n') line++;
    advance();
  }

  if (isAtEnd()) {
    Utils::error(line-1, "Unterminated string.");
    return;
  }

  // The closing ".
  advance();

  std::string value = source.substr(startPos+1, currentPos - startPos - 1);
  addToken(TokenType::STRING, value);
}

void Scanner::number() {
#ifdef NUMBER_USE_INT64_VARIANT
  bool has_dot = false;
#endif
  while (Utils::is_digit(peek())) advance();

  if (peek() == '.' && Utils::is_digit(peek(1))) {
#ifdef NUMBER_USE_INT64_VARIANT
    has_dot = true;
#endif
    // Consume the "."
    advance();

    while (Utils::is_digit(peek())) advance();
  }

#ifdef NUMBER_USE_INT64_VARIANT
  if (!has_dot) {
    int64_t value;
    auto s = source.substr(startPos, currentPos - startPos);
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec == std::errc() && ptr == s.data() + s.size()) {
      std::cout << value << std::endl;
      addToken(TokenType::NUMBER, Number(value));
      return;
    }
  }

  addToken(TokenType::NUMBER, Number(std::stod(source.substr(startPos, currentPos - startPos))));
#else
  addToken(TokenType::NUMBER, std::stod(source.substr(startPos, currentPos - startPos)));
#endif
}

void Scanner::identifier() {
  while (Utils::is_alphaNumeric(peek())) advance();

  const std::string value = source.substr(startPos, currentPos - startPos);
  const auto it = keywords.find(value);
  const auto tokenType = (it != keywords.end()) ? it->second : TokenType::IDENTIFIER;
  addToken(tokenType);
}

void Scanner::comment() {
  while (peek() != '*' or peek(1) != '/')
    advance();

  // Consume the "*/"
  advance();
  advance();
}