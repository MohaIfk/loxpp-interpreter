#pragma once
#include <unordered_map>
#include <string>
#include "types.hpp"
#include "Token.h"
#include "Errors.hpp"

class Environment {
  std::unordered_map<std::string, ObjPtr> values;
public:
  Environment* enclosing{};
  Environment();
  Environment(Environment&&) noexcept = default;
  Environment& operator=(Environment&&) noexcept = default;
  ~Environment();
  void setEnclosing(Environment *enclosing);
  Environment* ancestor(unsigned int depth);
  void clear();
  void define(const std::string &name, const ObjPtr &value);
  ObjPtr get(const Token &token);
  ObjPtr getAt(unsigned int depth, const Token &token);
  void assign(const Token &token, const ObjPtr &value);
  void assignAt(const unsigned int depth, const Token &token, const ObjPtr &value);

  size_t memoryUsage() const;
};