#include "Interpreter.h"

namespace Interpreter {
  Interpreter::Interpreter() {
    environment = std::make_shared<Environment::Environment>();
  }

  Interpreter::~Interpreter() {}

  Object Interpreter::evaluate(const Expr::Expr &expr) {
    return expr.accept(*this);
  }

  bool Interpreter::isTruthy(const Object &obj) const {
    return std::visit(
      []<typename  T>(T&& arg) -> bool {
        using Arg = std::decay_t<T>;

        if constexpr (std::is_same_v<Arg, std::monostate>) {
          return false;
        }
        else if constexpr (std::is_same_v<Arg, Number>) {
          return arg.asDouble() != 0.0;
        }
        else if constexpr (std::is_same_v<Arg, std::string>) {
          return !arg.empty();
        } else { // std::is_same_v<Arg, bool>
          return arg;
        }
      },
      obj);
  }

  bool Interpreter::isEqual(const Object &obj1, const Object &obj2) const {
    return std::visit(
      []<typename T0, typename T1>(T0&& arg1, T1&& arg2) -> bool {
        using Arg1 = std::decay_t<T0>;
        using Arg2 = std::decay_t<T1>;
        if constexpr (std::is_same_v<Arg1, std::monostate> && std::is_same_v<Arg2, std::monostate>) {
          return true;
        } else if constexpr (std::is_same_v<Arg1, std::monostate>) {
          return false;
        } else if constexpr (std::is_same_v<Arg1, Arg2>) {
          return arg1 == arg2;
        } else {
          return false;
        }
      }, obj1, obj2);
  }

  void Interpreter::checkNumberOperand(const Token &token, const Object &operand) {
    if (std::holds_alternative<Number>(operand)) return;
    throw RuntimeError(token, "Operand must be a number.");
  }

  void Interpreter::checkNumberOperand(const Token &token, const Object &left, const Object &right) {
    if (std::holds_alternative<Number>(left) && std::holds_alternative<Number>(right)) return;
    throw RuntimeError(token, "Operand must be a number.");
  }

  Object Interpreter::visitAssign(const Expr::Assign &expr) {
    Object value = evaluate(*expr.value);
    environment->assign(expr.name, std::move(value));
    return value;
  }

  Object Interpreter::visitBinary(const Expr::Binary &expr) {
    Object left = evaluate(*expr.left);
    Object right = evaluate(*expr.right);

    switch (expr._operator.type) {
      case TokenType::GREATER:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) > std::get<Number>(right);
      case TokenType::GREATER_EQUAL:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) >= std::get<Number>(right);
      case TokenType::LESS:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) < std::get<Number>(right);
      case TokenType::LESS_EQUAL:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) <= std::get<Number>(right);
      case TokenType::BANG_EQUAL:
        return !isEqual(left, right);
      case TokenType::EQUAL_EQUAL:
        return isEqual(left, right);
      case TokenType::MINUS:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) - std::get<Number>(right);
      case TokenType::PLUS:
        if (std::holds_alternative<Number>(left) && std::holds_alternative<Number>(right)) {
          return std::get<Number>(left) + std::get<Number>(right);
        }
        if (std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right)) {
          return std::get<std::string>(left) + std::get<std::string>(right);
        }
        if (std::holds_alternative<std::string>(left) && std::holds_alternative<Number>(right)) {
          return std::get<std::string>(left) + std::get<Number>(right).asString();
        }
        if (std::holds_alternative<Number>(left) && std::holds_alternative<std::string>(right)) {
          return std::get<Number>(left).asString() + std::get<std::string>(right);
        }
        throw RuntimeError(expr._operator, "Operands must be two numbers or two strings.");
      case TokenType::SLASH:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) / std::get<Number>(right);
      case TokenType::STAR:
        checkNumberOperand(expr._operator, left, right);
        return std::get<Number>(left) * std::get<Number>(right);
      default:
        throw RuntimeError(expr._operator, "Error when visitBinary unknown operator");
    }
  }

  Object Interpreter::visitGrouping(const Expr::Grouping &expr) {
    return evaluate(*expr.expression);
  }

  Object Interpreter::visitLiteral(const Expr::Literal &expr) {
    return expr.value;
  }

  Object Interpreter::visitUnary(const Expr::Unary &expr) {
    Object right = evaluate(*expr.right);

    switch (expr._operator.type) {
      case TokenType::BANG:
        return !isTruthy(right);
      case TokenType::MINUS:
        if (std::holds_alternative<Number>(right)) {
          return -std::get<Number>(right);
        }
        has_error = true;
      default: has_error = true;
    }

    return std::monostate{};
  }

  Object Interpreter::visitVariable(const Expr::Variable &expr) {
    return environment->get(expr.name);
  }

  void Interpreter::visitExpression(const Stmt::Expression &stmt) {
    evaluate(*stmt.expression);
  }

  void Interpreter::visitPrint(const Stmt::Print &stmt) {
    Object value = evaluate(*stmt.expression);
    std::cout << value << std::endl;
  }

  void Interpreter::visitVar(const Stmt::Var &stmt) {
    Object value = std::monostate{};
    if (stmt.initializer != nullptr) {
      value = evaluate(*stmt.initializer);
    }

    environment->define(stmt.name.lexeme, value);
  }

  void Interpreter::visitBlock(const Stmt::Block &stmt) {
    auto block_environment = std::make_shared<Environment::Environment>(environment);
    executeBlock(*stmt.statements, block_environment);
  }

  void Interpreter::execute(const Stmt::Stmt &stmt) {
    stmt.accept(*this);
  }

  void Interpreter::executeBlock(const std::vector<StmtPtr> &stmts, const std::shared_ptr<Environment::Environment> &block_environment) {
    const auto previous = environment;
    try {
      environment = block_environment;
      for (const auto &stmt : stmts) {
        execute(*stmt);
      }
    } catch (...) {
      environment = previous;
      std::cerr << "Error in execution" << std::endl;
    }
    environment = previous;
  }

  void Interpreter::interpret(const std::vector<StmtPtr> &stmts) {
    try {
      for (const auto &stmt : stmts) {
        execute(*stmt);
      }
    } catch (RuntimeError &e) {
      has_error = true;
      Utils::report_error(e.token.line, "", e.what());
    } catch (std::exception &e) {
      Utils::error(NAN, e.what());
    }
  }
}