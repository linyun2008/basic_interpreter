// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"

#include <iostream>

#include "utils/Error.hpp"
Program::Program() : programCounter_(0), programEnd_(0) {}

void Program::addStmt(int line, std::unique_ptr<Statement> stmt) {
  recorder_.add(line, std::move(stmt));
}

void Program::removeStmt(int line) {
  recorder_.remove(line);
}

void Program::run() {
  resetAfterRun();
  while (!programEnd_) {
    auto stmt = recorder_.get(programCounter_);
    if (stmt == nullptr) {
      return;
    }
    int next = recorder_.nextLine(programCounter_);
    programCounter_ = next;
    this->execute(const_cast<Statement*>(stmt));
    if (programCounter_ == next && next == -1) {
      programEnd_ = true;
    }
  }

}

void Program::execute(Statement* stmt) {
  stmt->execute(vars_,*this);
}

void Program::list()const {
  recorder_.printLines();
}

void Program::clear() {
  recorder_.clear();
  vars_.clear();
}

int Program::getPC() const noexcept {
  return programCounter_;
}

void Program::changePC(int newPC) {
  if (!recorder_.hasLine(newPC)) {
    throw BasicError("LINE NUMBER ERROR");
  }
  programCounter_ = newPC;
}

void Program::programEnd() {
  programEnd_ = true;
}

void Program::resetAfterRun() noexcept {
  programCounter_ = recorder_.nextLine(0);
  programEnd_ = false;
}