#pragma once
#include <memory>
#include <variant>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <functional>
#include "Number.hpp"

class LoxCallable;
using Object = std::variant<std::monostate, Number, std::string, bool, std::shared_ptr<LoxCallable>>;
class Token;
enum class TokenType : std::uint8_t;
namespace Expr {
  class Expr;
}
namespace Stmt {
  class Stmt;
  class Function;
}
using ExprPtr = std::unique_ptr<Expr::Expr>;
using StmtPtr = std::unique_ptr<Stmt::Stmt>;

class Scanner;
class Parser;
class ParseError;
class Environment;
class EnvironmentPool;
class EnvironmentHandler;
class Interpreter;

class LoxCallable {
public:
  virtual ~LoxCallable() = default;

  virtual int arity() = 0;
  virtual Object call(Interpreter &interpreter, std::vector<Object>& arguments) = 0;
};

class NativeFunction final : public LoxCallable {
  std::function<Object (Interpreter&, std::vector<Object>&)> func;
  int arity_;
public:
  NativeFunction(const int arity, std::function<Object (Interpreter&, std::vector<Object>&)> func) : arity_(arity), func(func) {}

  int arity() override { return arity_; }
  Object call(Interpreter &interpreter, std::vector<Object> &arguments) override {
    return func(interpreter, arguments);
  }
};

class LoxFunction final : public LoxCallable {
  const Stmt::Function *declaration;
  std::shared_ptr<EnvironmentHandler> closure;
  public:
  explicit LoxFunction(const Stmt::Function* declaration, const std::shared_ptr<EnvironmentHandler> &closure);

  int arity() override;
  Object call(Interpreter &interpreter, std::vector<Object> &arguments) override;

  std::string asString() const;
};