#include "Environment.h"

Environment::Environment() = default;
Environment::~Environment() = default;

void Environment::setEnclosing(Environment *enclosing) {
  if (this->enclosing) {
    throw std::runtime_error("Environment already set");
  }
  this->enclosing = enclosing;
}

void Environment::clear() {
  this->enclosing = nullptr;
  values.clear();
}

void Environment::define(const std::string &name, const Object &value) {
  values[name] = value;
}

Object Environment::get(const Token &token) {
  const auto it = values.find(token.lexeme);
  if (it == values.end()) {
    if (enclosing != nullptr) {
      return enclosing->get(token);
    }
    throw RuntimeError(token, "Undefined variable '" + token.lexeme + "'.");
  }
  return it->second;
}

void Environment::assign(const Token &token, const Object &value) {
  const auto it = values.find(token.lexeme);
  if (it != values.end()) {
    it->second = value;
    return;
  }
  if (enclosing != nullptr) {
    enclosing->assign(token, value);
    return;
  }
  throw RuntimeError(token, "Undefined variable '" + token.lexeme + "'.");
}