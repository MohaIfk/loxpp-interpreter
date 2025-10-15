#pragma once
#include <unordered_map>
#include <string>
#include "Token.h"
#include "Errors.h"

namespace Environment {
  class Environment {
    std::weak_ptr<Environment> enclosing;
    std::unordered_map<std::string, Object> values;
    public:
    Environment();
    explicit Environment(const std::weak_ptr<Environment> &enclosing);
    ~Environment();
    void define(const std::string &name, const Object &value);
    Object get(const Token &token);
    void assign(const Token &token, const Object &value);
  };
}