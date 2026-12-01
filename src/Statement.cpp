#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.
Rem_Statement::Rem_Statement(std::string source) : Statement(std::move(source)) {}
void Rem_Statement::execute(VarState& state, Program& program) const {}

Let_Statement::Let_Statement(std::string source, std::string variable, Expression* expression) : Statement(std::move(source)), variable(std::move(variable)), expression(expression) {}
void Let_Statement::execute(VarState& state, Program& program) const {
  int value = expression->evaluate(state);
  state.setValue(variable, value);
}
Let_Statement::~Let_Statement() {
  delete expression;
}


Print_Statement::Print_Statement(std::string source, Expression* expression) : Statement(std::move(source)), expression(expression) {}
void Print_Statement::execute(VarState& state, Program& program) const {
  int value = expression->evaluate(state);
  std::cout << value << std::endl;
}
Print_Statement::~Print_Statement() {
  delete expression;
}

Input_Statement::Input_Statement(std::string source, std::string variable) : Statement(std::move(source)), variable(std::move(variable)) {}
void Input_Statement::execute(VarState& state, Program& program) const {
  while (true) {
    std::cout << " ? ";
    std::string line;
    std::getline(std::cin, line);
    if (!line.empty() && line.back() == '\n') line.pop_back();
    std::istringstream ss(line);
    int value;
    if ((ss >> value)&&ss.eof()) {
      state.setValue(variable, value);
      return;
    }
    std::cout << "INVALID NUMBER" << std::endl;
  }
}

End_Statement::End_Statement(std::string source) : Statement(std::move(source)) {}
void End_Statement::execute(VarState& state, Program& program) const {
  program.programEnd();
}

GoTo_Statement::GoTo_Statement(std::string source, ConstExpression* line) : Statement(std::move(source)), line(line) {}
void GoTo_Statement::execute(VarState& state, Program& program) const {
  int targetline = line->evaluate(state);
  program.changePC(targetline);
}
GoTo_Statement::~GoTo_Statement() {
  delete line;
}

If_Statement::If_Statement(std::string source, CompoundExpression* judge, ConstExpression* line) : Statement(std::move(source)),judge(judge), line(line) {}
void If_Statement::execute(VarState& state, Program& program) const {
  if (judge->evaluate(state)) {
    int targetline = line->evaluate(state);
    program.changePC(targetline);
  }
}
If_Statement::~If_Statement() {
  delete judge;
  delete line;
}

Indent_Statement::Indent_Statement(std::string source) : Statement(std::move(source)) {}
void Indent_Statement::execute(VarState& state, Program& program) const {
  state.indent();
}

Dedent_Statement::Dedent_Statement(std::string source) : Statement(std::move(source)) {}
void Dedent_Statement::execute(VarState& state, Program& program) const {
  state.dedent();
}