#pragma once
#include "Utils.h"
#include "Expr.hpp"
#include "Stmt.hpp"
#include "Token.h"
#include "Number.hpp"
#include <iostream>
#include <vector>
#include "Parser.h"

namespace Interpreter {
  class RuntimeError final : public std::runtime_error {
  public:
    Token token;
    using std::runtime_error::runtime_error;

    RuntimeError(const Token &token, const std::string &message) : std::runtime_error(message), token(token) {};
  };

  class Interpreter final : public Expr::ExprVisitor, public Stmt::StmtVisitor {
    Object evaluate(const Expr::Expr& expr);
    bool isTruthy(const Object& obj) const;
    bool isEqual(const Object& obj1, const Object& obj2) const;

    static void checkNumberOperand(const Token &token, const Object& operand);
    static void checkNumberOperand(const Token &token, const Object& left, const Object& right);
  public:
    bool has_error = false;
    ~Interpreter() override;

    Object visitBinary(const Expr::Binary& expr) override;
    Object visitGrouping(const Expr::Grouping& expr) override;
    Object visitLiteral(const Expr::Literal& expr) override;
    Object visitUnary(const Expr::Unary& expr) override;
    Object visitVariable(const Expr::Variable &expr) override;

    void visitExpression(const Stmt::Expression &stmt) override;
    void visitPrint(const Stmt::Print &stmt) override;
    void visitVar(const Stmt::Var &stmt) override;

    void execute(const Stmt::Stmt& stmt);
    void interpret(const std::vector<StmtPtr> &expr);
  };
}