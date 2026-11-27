// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include <iostream>
Program::Program() : programCounter_(0), programEnd_(0) {}

void Program::addStmt(int line, Statement* stmt) {
  recorder_.add(line, stmt);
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
    this->execute(const_cast<Statement*>(stmt));
    int next = recorder_.nextLine(programCounter_);
    if (next != -1) {
      programCounter_ = next;
    }else {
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
}

int Program::getPC() const noexcept {
  return programCounter_;
}

void Program::changePC(int newPC) {
  programCounter_ = newPC;
}

void Program::programEnd() {
  programEnd_ = true;
}

void Program::resetAfterRun() noexcept {
  programCounter_ = 0;
  programEnd_ = false;
  vars_.clear();
  recorder_.clear();
}