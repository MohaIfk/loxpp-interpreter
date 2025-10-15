#include "Environment.h"

namespace Environment {
  Environment::Environment() {}
  Environment::Environment(const std::weak_ptr<Environment> &enclosing) : enclosing(enclosing) {}
  Environment::~Environment() {}

  void Environment::define(const std::string &name, const Object &value) {
    values[name] = value;
  }

  Object Environment::get(const Token &token) {
    const auto it = values.find(token.lexeme);
    if (it == values.end()) {
      if (const auto shared = enclosing.lock()) {
        return shared->get(token);
      }
      throw Interpreter::RuntimeError(token, "Undefined variable '" + token.lexeme + "'.");
    }
    return it->second;
  }

  void Environment::assign(const Token &token, const Object &value) {
    const auto it = values.find(token.lexeme);
    if (it != values.end()) {
      it->second = value;
      return;
    }
    if (const auto shared = enclosing.lock()) {
      shared->assign(token, value);
    }
    throw Interpreter::RuntimeError(token, "Undefined variable '" + token.lexeme + "'.");
  }

}