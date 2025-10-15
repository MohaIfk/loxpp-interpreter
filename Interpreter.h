#pragma once
#include "Utils.h"
#include "Expr.hpp"
#include "Stmt.hpp"
#include "Token.h"
#include "Number.hpp"
#include <iostream>
#include <vector>
#include "Parser.h"
#include  "Environment.h"
#include "Errors.h"

namespace Interpreter {
  class Interpreter final : public Expr::ExprVisitor, public Stmt::StmtVisitor {
    std::shared_ptr<Environment::Environment> environment;
    Object evaluate(const Expr::Expr& expr);
    bool isTruthy(const Object& obj) const;
    bool isEqual(const Object& obj1, const Object& obj2) const;

    static void checkNumberOperand(const Token &token, const Object& operand);
    static void checkNumberOperand(const Token &token, const Object& left, const Object& right);
  public:
    bool has_error = false;
    Interpreter();
    ~Interpreter() override;

    Object visitAssign(const Expr::Assign &expr) override;
    Object visitBinary(const Expr::Binary& expr) override;
    Object visitGrouping(const Expr::Grouping& expr) override;
    Object visitLiteral(const Expr::Literal& expr) override;
    Object visitUnary(const Expr::Unary& expr) override;
    Object visitVariable(const Expr::Variable &expr) override;

    void visitExpression(const Stmt::Expression &stmt) override;
    void visitPrint(const Stmt::Print &stmt) override;
    void visitVar(const Stmt::Var &stmt) override;
    void visitBlock(const Stmt::Block &stmt) override;

    void execute(const Stmt::Stmt& stmt);
    void executeBlock(const std::vector<StmtPtr> &stmts, const std::shared_ptr<Environment::Environment> &block_environment);
    void interpret(const std::vector<StmtPtr> &expr);
  };
}