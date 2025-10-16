#pragma once
#include <unordered_map>
#include <string>
#include "types.hpp"
#include "Token.h"
#include "Errors.h"

class Environment {
  Environment* enclosing{};
  std::unordered_map<std::string, Object> values;
public:
  Environment();
  ~Environment();
  void setEnclosing(Environment *enclosing);
  void clear();
  void define(const std::string &name, const Object &value);
  Object get(const Token &token);
  void assign(const Token &token, const Object &value);
};