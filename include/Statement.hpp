#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {
 public:
  explicit Statement(std::string source);
  virtual ~Statement() = default;

  virtual void execute(VarState& state, Program& program) const = 0;

  const std::string& text() const noexcept;

 private:
  std::string source_;
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
class Rem_Statement : public Statement {
public:
  Rem_Statement(std::string source);
  void execute(VarState& state, Program& program) const override;
};

class Let_Statement : public Statement {
private:
  std::string variable;
  std::unique_ptr<Expression> expression;
public:
  Let_Statement(std::string source, std::string variable, std::unique_ptr<Expression> expression);
  void execute(VarState& state, Program& program) const override;
};

class Print_Statement : public Statement {
private:
  std::unique_ptr<Expression> expression;
public:
  Print_Statement(std::string source, std::unique_ptr<Expression> expression);
  void execute(VarState& state, Program& program) const override;
};

class Input_Statement : public Statement {
private:
  std::string variable;
public:
  Input_Statement(std::string source, std::string variable);
  void execute(VarState& state, Program& program) const override;
};

class End_Statement : public Statement {
public:
  End_Statement(std::string source);
  void execute(VarState& state, Program& program) const override;
};

class GoTo_Statement : public Statement {
private:
  std::unique_ptr<ConstExpression> line;
public:
  GoTo_Statement(std::string source, std::unique_ptr<ConstExpression> line);
  void execute(VarState& state, Program& program) const override;
};

class If_Statement : public Statement {
private:
  std::unique_ptr<CompoundExpression> judge;
  std::unique_ptr<ConstExpression> line;
public:
  If_Statement(std::string source, std::unique_ptr<CompoundExpression> judge, std::unique_ptr<ConstExpression> line);
  void execute(VarState& state, Program& program) const override;
};

class Indent_Statement : public Statement {
public:
  Indent_Statement(std::string source);
  void execute(VarState& state, Program& program) const override;
};

class Dedent_Statement : public Statement {
public:
  Dedent_Statement(std::string source);
  void execute(VarState& state, Program& program) const override;
};