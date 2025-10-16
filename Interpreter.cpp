#include "Interpreter.h"

LoxFunction::LoxFunction(const Stmt::Function* declaration, const std::shared_ptr<EnvironmentHandler> &closure) : declaration(declaration), closure(closure) {}

int LoxFunction::arity() {
  return declaration->params.size();
}

Object LoxFunction::call(Interpreter &interpreter, std::vector<Object> &arguments) {
  auto environment = interpreter.environmentPool.acquire();
  environment->get()->setEnclosing(closure->get());
  for (int i = 0; i < declaration->params.size(); i++) {
    environment->get()->define(declaration->params[i].lexeme, arguments[i]);
  }

  try {
    interpreter.executeBlock(*declaration->body, environment);
  } catch (Return &err) {
    return std::move(err.obj);
  }
  return Object(std::monostate{});
}

std::string LoxFunction::asString() const {
  return "<fn " + declaration->name.lexeme + ">";
}

Interpreter::Interpreter() : environmentPool(20) {
  environment = environmentPool.acquire();
  globals = environment;
  globals->get()->define(
    "clock",
    std::make_shared<NativeFunction>(
      0,
      [](Interpreter& interpreter, const std::vector<Object>&) {
        return Number(static_cast<double>(std::chrono::high_resolution_clock::now().time_since_epoch().count()) / 1000);
      }
    )
  );
}

Interpreter::~Interpreter() = default;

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
      } else if constexpr (std::is_same_v<Arg, std::shared_ptr<LoxCallable>>) { // std::is_same_v<Arg, bool>
        return arg != nullptr;
      } else {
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
  environment->get()->assign(expr.name, value);
  return value;
}

Object Interpreter::visitBinary(const Expr::Binary &expr) {
  const Object left = evaluate(*expr.left);
  const Object right = evaluate(*expr.right);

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

Object Interpreter::visitCall(const Expr::Call &expr) {
  Object callee = evaluate(*expr.callee);
  std::vector<Object> arguments;
  arguments.reserve(expr.arguments->size());
  for (auto& arg : *expr.arguments) {
    arguments.push_back(evaluate(*arg));
  }
  if (const auto function = std::get_if<std::shared_ptr<LoxCallable>>(&callee)) {
    if (arguments.size() != (*function)->arity()) {
      throw new RuntimeError(expr.paren, std::format("Expected {} arguments but got {}.", (*function)->arity(), arguments.size()));
    }
    return (*function)->call(*this, arguments);
  }
  throw RuntimeError(expr.paren, "Can only call functions and classes.");
}

Object Interpreter::visitGrouping(const Expr::Grouping &expr) {
  return evaluate(*expr.expression);
}

Object Interpreter::visitLiteral(const Expr::Literal &expr) {
  return expr.value;
}

Object Interpreter::visitLogical(const Expr::Logical &expr) {
  Object left = evaluate(*expr.left);

  if (expr._operator.type == TokenType::OR) {
    if (isTruthy(left)) return left;
  } else {
    if (!isTruthy(left)) return left;
  }

  return evaluate(*expr.right);
}

Object Interpreter::visitUnary(const Expr::Unary &expr) {
  const Object right = evaluate(*expr.right);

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

  return Object(std::monostate{});
}

Object Interpreter::visitVariable(const Expr::Variable &expr) {
  return environment->get()->get(expr.name);
}

void Interpreter::visitExpression(const Stmt::Expression &stmt) {
  evaluate(*stmt.expression);
}

void Interpreter::visitFunction(const Stmt::Function &stmt) {
  const Object func = Object(std::make_shared<LoxFunction>(&stmt, environment));
  environment->get()->define(stmt.name.lexeme, func);
}

void Interpreter::visitPrint(const Stmt::Print &stmt) {
  Object value = evaluate(*stmt.expression);
  std::cout << value << std::endl;
}

void Interpreter::visitReturn(const Stmt::Return &stmt) {
  Object value = std::monostate{};
  if (stmt.value != nullptr) value = evaluate(*stmt.value);

  throw Return(value);
}

void Interpreter::visitVar(const Stmt::Var &stmt) {
  Object value = std::monostate{};
  if (stmt.initializer != nullptr) {
    value = evaluate(*stmt.initializer);
  }

  environment->get()->define(stmt.name.lexeme, value);
}

void Interpreter::visitWhile(const Stmt::While &stmt) {
  while (isTruthy(evaluate(*stmt.condition))) {
    execute(*stmt.body);
  }
}

void Interpreter::visitBlock(const Stmt::Block &stmt) {
  auto block_environment = environmentPool.acquire();
  block_environment->get()->setEnclosing(environment->get());
  executeBlock(*stmt.statements, block_environment);
}

void Interpreter::visitIf(const Stmt::If &stmt) {
  if (isTruthy(evaluate(*stmt.condition))) {
    execute(*stmt.thenBranch);
  } else if (stmt.elseBranch != nullptr) {
    execute(*stmt.elseBranch);
  }
}

void Interpreter::execute(const Stmt::Stmt &stmt) {
  stmt.accept(*this);
}

void Interpreter::executeBlock(const std::vector<StmtPtr> &stmts, std::shared_ptr<EnvironmentHandler> block_environment) {
  auto previous = std::move(environment);
  try {
    environment = std::move(block_environment);
    for (const auto &stmt : stmts) {
      execute(*stmt);
    }
  } catch (Return&) {
    environment = std::move(previous);
    throw;
  } catch (RuntimeError& e) {
    Utils::report_error(e.token.line, "", e.what());
    environment = std::move(previous);
    std::cerr << "Error in execution" << std::endl;
  }
  environment = std::move(previous);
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