#include "Interpreter.h"

class LoxFunction final : public LoxCallable, public std::enable_shared_from_this<LoxFunction> {
  const Stmt::Function *declaration;
  std::shared_ptr<EnvironmentHandler> closure;
  bool isInitializer;
public:
  bool isStatic;

  explicit LoxFunction(const Stmt::Function* declaration, const std::shared_ptr<EnvironmentHandler> &closure, const bool isInitializer = false, const bool isStatic = false) : declaration(declaration), closure(closure), isInitializer(isInitializer), isStatic(isStatic) {}
  ~LoxFunction() override {};

  int arity() override {
    return declaration->params.size();
  }

  ObjPtr call(Interpreter &interpreter, std::vector<ObjPtr> &arguments) override {
    const auto environment = interpreter.environmentPool.acquire();
    environment->get()->setEnclosing(closure->get());
    for (int i = 0; i < declaration->params.size(); i++) {
      environment->get()->define(declaration->params[i].lexeme, arguments[i]);
    }
    auto nil = std::make_shared<Object>(std::monostate{});
    try {
      interpreter.executeBlock(*declaration->body, environment);
    } catch (Return &err) {
      if (isInitializer) return closure->get()->getAt(0, Token(TokenType::THIS, "this", nil, 0, 0));
      return err.obj;
    }
    if (isInitializer) return closure->get()->getAt(0, Token(TokenType::THIS, "this", nil, 0, 0));
    return nil;
  }

  void defineThis(const ObjPtr &obj) {
    closure->get()->define("this", obj);
  }

  std::shared_ptr<LoxFunction> bind(Interpreter &interpreter, std::shared_ptr<LoxInstance> instance) {
    auto environment = interpreter.environmentPool.acquire();
    environment->get()->setEnclosing(closure->get());
    auto fun = std::make_shared<LoxFunction>(declaration, environment, isInitializer);
    if (!isStatic) environment->get()->define("this", std::make_shared<Object>(instance));
    return fun;
    fun->defineThis(std::make_shared<Object>(instance));
    return std::make_shared<LoxFunction>(declaration, environment, isInitializer);
  }

  std::string asString() override {
    return "<fn " + declaration->name.lexeme + " at=\"" + std::to_string(reinterpret_cast<std::uintptr_t>(this)) + "\">";
  }
};

class LoxClass final : public LoxCallable, public std::enable_shared_from_this<LoxClass> {
  std::unordered_map<std::string, std::shared_ptr<LoxFunction>> methods;
  std::vector<std::shared_ptr<LoxInstance>> instances;
  std::shared_ptr<LoxClass> superclass;
public:
  std::string name;
  explicit LoxClass(const std::string &name, std::shared_ptr<LoxClass> superclass, const std::unordered_map<std::string, std::shared_ptr<LoxFunction>> &methods) : methods(methods), superclass(superclass), name(name) {}

  int arity() override {
    const std::shared_ptr<LoxFunction> initializer = getFunction("init");
    if (initializer == nullptr) return 0;
    return initializer->arity();
  }

  ObjPtr call(Interpreter &interpreter, std::vector<ObjPtr> &arguments) override {
    const std::shared_ptr<LoxFunction> initializer = getFunction("init");
    auto instance = create_instance();
    if (initializer != nullptr) {
      initializer->bind(interpreter, instance)->call(interpreter, arguments);
    }
    return std::make_shared<Object>(instance);
  }

  std::shared_ptr<LoxInstance> create_instance() {
    auto i = std::make_shared<LoxInstance>(shared_from_this());
    instances.push_back(i);
    return i;
  }

  std::string asString() override {
    return "<Class name=\"" + name + "\" at=\"" + std::to_string(reinterpret_cast<std::uintptr_t>(this)) + "\">";
  }

  std::shared_ptr<LoxFunction> getFunction(const std::string &name) {
    auto it = methods.find(name);
    if (it == methods.end()) {
      if (superclass != nullptr) {
        return superclass->getFunction(name);
      }
      return nullptr;
    }
    return it->second;
  }

  std::shared_ptr<LoxFunction> getStaticFunction(const std::string &name) {
    auto it = methods.find(name);
    if (it == methods.end()) {
      if (superclass != nullptr) {
        return superclass->getStaticFunction(name);
      }
      return nullptr;
    }
    if (it->second->isStatic) {
      it->second->defineThis(std::make_shared<Object>(shared_from_this()));
      return it->second;
    }
    return nullptr;
  }
};

class LoxInstance : public std::enable_shared_from_this<LoxInstance> {
  std::shared_ptr<LoxClass> klass;
  std::unordered_map<std::string, ObjPtr> fields;
public:
  explicit LoxInstance(const std::shared_ptr<LoxClass> &klass) : klass(klass) {}

  std::string asString() {
    return "<ClassInstance name=\"" + klass->name + "\" at=\"" + std::to_string(reinterpret_cast<std::uintptr_t>(this)) + "\">";
  }

  std::string typeName() const {
    return klass->name;
  }

  ObjPtr get(Interpreter &interpreter, const Token &name) {
    auto it = fields.find(name.lexeme);
    if (it != fields.end()) {
      return it->second;
    }

    if (auto methods = klass->getFunction(name.lexeme); methods != nullptr)
      return std::make_shared<Object>(methods->bind(interpreter, shared_from_this()));

    throw RuntimeError(name, "Undefined property '" + name.lexeme + "'.");
  }

  void set(const Token &name, const ObjPtr &value) {
    fields[name.lexeme] = value;
  }
};

Interpreter::Interpreter() : environmentPool(20) {
  environment = environmentPool.acquire();
  globals = environment;
  globals->get()->define(
    "clock",
    std::make_shared<Object>(std::make_shared<NativeFunction>(
      0,
      [](Interpreter& interpreter, const std::vector<ObjPtr>&) {
        return std::make_shared<Object>(Number(static_cast<double>(std::chrono::high_resolution_clock::now().time_since_epoch().count()) / 1000));
      }
    ))
  );
  globals->get()->define("memusage", std::make_shared<Object>(std::make_shared<NativeFunction>(
      0,
      [](Interpreter& interpreter, const std::vector<ObjPtr>& args) -> ObjPtr {
        return std::make_shared<Object>(Number(interpreter.environmentPool.memoryUsage()));
      }
    )));
  globals->get()->define("sin", std::make_shared<Object>(std::make_shared<NativeFunction>(
      1,
      [](Interpreter& interpreter, const std::vector<ObjPtr>& args) {
        if ( std::holds_alternative<Number>(*args[0])) {
          return std::make_shared<Object>(Number(std::sin(std::get<Number>(*args[0]).asDouble())));
        }
        return std::make_shared<Object>(std::monostate{});
      }
    )));
  globals->get()->define("typeof", std::make_shared<Object>(std::make_shared<NativeFunction>(
      1,
      [](Interpreter& interpreter, const std::vector<ObjPtr>& args) {
        return std::visit([]<typename T0>(T0&& arg) -> ObjPtr {
          using Arg = std::decay_t<T0>;
          if constexpr (std::is_same_v<Arg, std::monostate>) {
            return std::make_shared<Object>("Nil");
          } else if constexpr (std::is_same_v<Arg, Number>) {
            return std::make_shared<Object>("Number");
          } if constexpr (std::is_same_v<Arg, std::string>) {
            return std::make_shared<Object>("String");
          } if constexpr (std::is_same_v<Arg, bool>) {
            return std::make_shared<Object>("Bool");
          } if constexpr (std::is_same_v<Arg, std::shared_ptr<LoxCallable>>) {
            return std::make_shared<Object>("Callable");
          } if constexpr (std::is_same_v<Arg, std::shared_ptr<LoxInstance>>) {
            return std::make_shared<Object>(arg->typeName());
          }
          return std::make_shared<Object>("Nil");
        }, *args[0]);
      }
    )));
}

Interpreter::~Interpreter() = default;

ObjPtr Interpreter::evaluate(const Expr::Expr &expr) {
  return expr.accept(*this);
}

std::string Interpreter::getObjType(const ObjPtr &obj) {
  return std::visit([]<typename T0>(T0&& arg) -> std::string {
    using Arg = std::decay_t<T0>;
    if constexpr (std::is_same_v<Arg, std::monostate>) {
      return "Nil";
    } else if constexpr (std::is_same_v<Arg, Number>) {
      return "Number";
    } if constexpr (std::is_same_v<Arg, std::string>) {
      return "String";
    } if constexpr (std::is_same_v<Arg, bool>) {
      return "Bool";
    } if constexpr (std::is_same_v<Arg, std::shared_ptr<LoxCallable>>) {
      return "Callable";
    } if constexpr (std::is_same_v<Arg, std::shared_ptr<LoxInstance>>) {
      return arg->typeName();
    }
    return "Nil";
  }, *obj);
}

bool Interpreter::isTruthy(const ObjPtr &obj) const {
  return std::visit(
    []<typename  T>(T&& arg) -> bool {
      using Arg = std::decay_t<T>;

      if constexpr (std::is_same_v<Arg, std::monostate>) {
        return false;
      }
      else if constexpr (std::is_same_v<Arg, Number>) {
        return arg.asDouble() != 0.0;
      } else if constexpr (std::is_same_v<Arg, std::string>) {
        return !arg.empty();
      } else if constexpr (std::is_same_v<Arg, std::shared_ptr<LoxCallable>> || std::is_same_v<Arg, std::shared_ptr<LoxInstance>>) {
        return arg != nullptr;
      } else { // std::is_same_v<Arg, bool>
        return arg;
      }
    },
    *obj);
}

bool Interpreter::isEqual(const ObjPtr &obj1, const ObjPtr &obj2) const {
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
    }, *obj1, *obj2);
}

void Interpreter::checkNumberOperand(const Token &token, const ObjPtr &operand) {
  if (std::holds_alternative<Number>(*operand)) return;
  throw RuntimeError(token, "Operand must be a number.");
}

void Interpreter::checkNumberOperand(const Token &token, const ObjPtr &left, const ObjPtr &right) {
  if (std::holds_alternative<Number>(*left) && std::holds_alternative<Number>(*right)) return;
  throw RuntimeError(token, "Operand must be a number.");
}

ObjPtr Interpreter::visitAssign(const Expr::Assign &expr) {
  ObjPtr value = evaluate(*expr.value);
  const auto it = locals.find(&expr);
  if (it != locals.end()) {
    const unsigned int depth = it->second;
    environment->get()->assignAt(depth, expr.name, value);
  } else {
      globals->get()->assign(expr.name, value);
  }
  return value;
}

ObjPtr Interpreter::visitBinary(const Expr::Binary &expr) {
  const ObjPtr left = evaluate(*expr.left);
  const ObjPtr right = evaluate(*expr.right);

  switch (expr._operator.type) {
    case TokenType::GREATER:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) > std::get<Number>(*right));
    case TokenType::GREATER_EQUAL:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) >= std::get<Number>(*right));
    case TokenType::LESS:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) < std::get<Number>(*right));
    case TokenType::LESS_EQUAL:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) <= std::get<Number>(*right));
    case TokenType::BANG_EQUAL:
      return std::make_shared<Object>(!isEqual(left, right));
    case TokenType::EQUAL_EQUAL:
      return std::make_shared<Object>(isEqual(left, right));
    case TokenType::MINUS:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) - std::get<Number>(*right));
    case TokenType::PLUS:
      if (std::holds_alternative<Number>(*left) && std::holds_alternative<Number>(*right)) {
        return std::make_shared<Object>(std::get<Number>(*left) + std::get<Number>(*right));
      }
      if (std::holds_alternative<std::string>(*left) && std::holds_alternative<std::string>(*right)) {
        return std::make_shared<Object>(std::get<std::string>(*left) + std::get<std::string>(*right));
      }
      if (std::holds_alternative<std::string>(*left) && std::holds_alternative<Number>(*right)) {
        return std::make_shared<Object>(std::get<std::string>(*left) + std::get<Number>(*right).asString());
      }
      if (std::holds_alternative<Number>(*left) && std::holds_alternative<std::string>(*right)) {
        return std::make_shared<Object>(std::get<Number>(*left).asString() + std::get<std::string>(*right));
      }
      throw RuntimeError(expr._operator, "Operands must be two numbers or two strings.");
    case TokenType::SLASH:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) / std::get<Number>(*right));
    case TokenType::STAR:
      checkNumberOperand(expr._operator, left, right);
      return std::make_shared<Object>(std::get<Number>(*left) * std::get<Number>(*right));
    default:
      throw RuntimeError(expr._operator, "Error when visitBinary unknown operator");
  }
}

ObjPtr Interpreter::visitCall(const Expr::Call &expr) {
  const ObjPtr callee = evaluate(*expr.callee);
  std::vector<ObjPtr> arguments;
  arguments.reserve(expr.arguments->size());
  for (auto& arg : *expr.arguments) {
    arguments.push_back(evaluate(*arg));
  }
  if (const auto function = std::get_if<std::shared_ptr<LoxCallable>>(callee.get())) {
    if (arguments.size() != (*function)->arity()) {
      throw new RuntimeError(expr.paren, std::format("Expected {} arguments but got {}.", (*function)->arity(), arguments.size()));
    }
    return (*function)->call(*this, arguments);
  }
  throw RuntimeError(expr.paren, "Can only call functions and classes, tying to call a \"" + getObjType(callee) + "\".");
}

ObjPtr Interpreter::visitGet(const Expr::Get &expr) {
  const ObjPtr object = evaluate(*expr.object);
  if (const auto object_ins = std::get_if<std::shared_ptr<LoxInstance>>(object.get())) {
    return object_ins->get()->get(*this, expr.name);
  }
  if (const auto object_class = std::get_if<std::shared_ptr<LoxCallable>>(object.get())) {
    if (auto _class = dynamic_cast<LoxClass*>(object_class->get())) {
      if (auto function = _class->getStaticFunction(expr.name.lexeme); function != nullptr) {
        return std::make_shared<Object>(function);
      }
    }
  }
  throw RuntimeError(expr.name, "Only instances have properties.");
}

ObjPtr Interpreter::visitGrouping(const Expr::Grouping &expr) {
  return evaluate(*expr.expression);
}

ObjPtr Interpreter::visitLiteral(const Expr::Literal &expr) {
  return expr.value;
}

ObjPtr Interpreter::visitLogical(const Expr::Logical &expr) {
  ObjPtr left = evaluate(*expr.left);

  if (expr._operator.type == TokenType::OR) {
    if (isTruthy(left)) return left;
  } else {
    if (!isTruthy(left)) return left;
  }

  return evaluate(*expr.right);
}

ObjPtr Interpreter::visitSet(const Expr::Set &expr) {
  ObjPtr object = evaluate(*expr.object);

  if (const auto object_ins = *std::get_if<std::shared_ptr<LoxInstance>>(object.get())) {
    ObjPtr value = evaluate(*expr.value);
    object_ins->set(expr.name, value);
    return value;
  }
  throw RuntimeError(expr.name, "Only instances have fields.");
}

ObjPtr Interpreter::visitSuper(const Expr::Super &expr) {
  auto it = locals.find(&expr);
  if (it == locals.end()) {
    return std::make_shared<Object>(std::monostate{});
  }
  if (const auto sc = std::get_if<std::shared_ptr<LoxCallable>>(environment->get()->getAt(it->second, Token{TokenType::SUPER, "super", std::make_shared<Object>(std::monostate{}), 0 ,0}).get())) {
    if (const auto superclass = dynamic_cast<LoxClass*>(sc->get())) {
      if (const auto object = std::get_if<std::shared_ptr<LoxInstance>>(environment->get()->getAt(it->second, Token{TokenType::THIS, "this", std::make_shared<Object>(std::monostate{}), 0 ,0}).get())) {
        const auto method = superclass->getFunction(expr.method.lexeme);
        if (method == nullptr) {
          throw RuntimeError(expr.method, "Undefined property '" + expr.method.lexeme + "'.");
        }
        return std::make_shared<Object>(method->bind(*this, *object));
      }
    }
  }
  return std::make_shared<Object>(std::monostate{});
}

ObjPtr Interpreter::visitThis(const Expr::This &expr) {
  return lookUpVariable(expr.keyword, expr);
}

ObjPtr Interpreter::visitUnary(const Expr::Unary &expr) {
  const ObjPtr right = evaluate(*expr.right);

  switch (expr._operator.type) {
    case TokenType::BANG:
      return std::make_shared<Object>(!isTruthy(right));
    case TokenType::MINUS:
      if (std::holds_alternative<Number>(*right)) {
        return std::make_shared<Object>(-std::get<Number>(*right));
      }
      has_error = true;
    default: has_error = true;
  }

  return std::make_shared<Object>(std::monostate{});
}

ObjPtr Interpreter::visitVariable(const Expr::Variable &expr) {
  return lookUpVariable(expr.name, expr);
}

void Interpreter::visitExpression(const Stmt::Expression &stmt) {
  evaluate(*stmt.expression);
}

void Interpreter::visitFunction(const Stmt::Function &stmt) {
  const ObjPtr func = std::make_shared<Object>(std::make_shared<LoxFunction>(&stmt, environment));
  environment->get()->define(stmt.name.lexeme, func);
}

void Interpreter::visitClass(const Stmt::Class &stmt) {
  ObjPtr superclass = nullptr;
  std::shared_ptr<LoxClass> superclassptr = nullptr;
  if (stmt.superclass != nullptr) {
    superclass = evaluate(*stmt.superclass);
    if (const auto object_class = std::get_if<std::shared_ptr<LoxCallable>>(superclass.get())) {
      if (auto d = dynamic_cast<LoxClass*>(object_class->get()); d == nullptr) {
        has_error = true;
        throw RuntimeError(stmt.superclass->name, "Superclass must be a class.");
      } else {
        superclassptr = std::shared_ptr<LoxClass>(d);
      }
    } else {
      has_error = true;
      throw RuntimeError(stmt.superclass->name, "Superclass must be a class.");
    }
  }

  environment->get()->define(stmt.name.lexeme, std::make_shared<Object>(std::monostate{}));

  std::shared_ptr<EnvironmentHandler> g = nullptr;
  if (superclassptr != nullptr) {
    const auto env = environmentPool.acquire();
    env.get()->get()->setEnclosing(environment->get());
    g = environment;
    environment = env;
    environment->get()->define("super", superclass);
  }

  std::unordered_map<std::string, std::shared_ptr<LoxFunction>> methods;
  for (const auto& method: *stmt.methods) {
    const auto func = std::make_shared<LoxFunction>(method.get(), environment, (method->name.lexeme == "init"), method.get()->is_static);
    methods[method->name.lexeme] = func;
  }

  const ObjPtr cls = std::make_shared<Object>(std::make_shared<LoxClass>(stmt.name.lexeme, superclassptr, methods));

  if (superclassptr != nullptr) {
    environment = g;
  }
  environment->get()->assign(stmt.name, cls);
}

void Interpreter::visitPrint(const Stmt::Print &stmt) {
  ObjPtr value = evaluate(*stmt.expression);
  std::string text =  std::visit(
    []<typename T>(T&& arg) -> std::string {
      using U = std::decay_t<T>;
      if constexpr (std::is_same_v<U, std::monostate>) {
        return "nil";
      } else if constexpr (std::is_same_v<U, Number>) {
        return arg.asString();
      }
      else if constexpr (std::is_same_v<U, std::string>) {
        return arg;
      } else if constexpr (std::is_same_v<U, std::shared_ptr<LoxCallable>> || std::is_same_v<U, std::shared_ptr<LoxInstance>>) {
        return arg->asString();
      } else { // std::is_same_v<T, bool>
        return arg ? "true" : "false";
      }
    },
  *value
  );
  std::cout << text << std::endl;
}

void Interpreter::visitReturn(const Stmt::Return &stmt) {
  auto value = std::make_shared<Object>(std::monostate{});
  if (stmt.value != nullptr) value = evaluate(*stmt.value);

  throw Return(value);
}

void Interpreter::visitVar(const Stmt::Var &stmt) {
  auto value = std::make_shared<Object>(std::monostate{});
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
  const auto block_environment = environmentPool.acquire();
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

void Interpreter::interpret(const std::shared_ptr<std::vector<StmtPtr>> &stmts) {
  try {
    for (const auto &stmt : *stmts) {
      execute(*stmt);
    }
  } catch (RuntimeError &e) {
    has_error = true;
    Utils::report_error(e.token.line, "", e.what());
  } catch (std::exception &e) {
    has_error = true;
    Utils::error(NAN, e.what());
  }
}

void Interpreter::resolve(const Expr::Expr &expr, const unsigned int depth) {
  locals[&expr] = depth;
}

ObjPtr Interpreter::lookUpVariable(const Token &name, const Expr::Expr &expr) {
  auto it = locals.find(&expr);
  if (it != locals.end()) {
    unsigned int depth = it->second;
    return environment->get()->getAt(depth, name);
  }
  return globals->get()->get(name);
}