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
class LoxInstance;
using Object = std::variant<std::monostate, Number, std::string, bool, std::shared_ptr<LoxCallable>, std::shared_ptr<LoxInstance>>;
class Token;
enum class TokenType : std::uint8_t;
namespace Expr {
  struct Expr;
}
namespace Stmt {
  struct Stmt;
  struct Function;
}
using ExprPtr = std::unique_ptr<Expr::Expr>;
using StmtPtr = std::unique_ptr<Stmt::Stmt>;
using ObjPtr = std::shared_ptr<Object>;

class Scanner;
class Parser;
class ParseError;
class Resolver;
class Interpreter;

class LoxCallable {
public:
  virtual ~LoxCallable() = default;

  virtual int arity() = 0;
  virtual ObjPtr call(Interpreter &interpreter, std::vector<ObjPtr>& arguments) = 0;
  virtual std::string asString() = 0;
};

class NativeFunction final : public LoxCallable {
  std::function<ObjPtr (Interpreter&, std::vector<ObjPtr>&)> func;
  int arity_;
public:
  NativeFunction(const int arity, std::function<ObjPtr (Interpreter&, std::vector<ObjPtr>&)> func) : arity_(arity), func(func) {}

  int arity() override { return arity_; }
  ObjPtr call(Interpreter &interpreter, std::vector<ObjPtr> &arguments) override {
    return func(interpreter, arguments);
  }
  std::string asString() override {
    return "<NativeFunction at=\"" + std::to_string(reinterpret_cast<std::uintptr_t>(this)) + "\">";
  }
};
