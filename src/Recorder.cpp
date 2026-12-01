// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include <iostream>
#include <map>
void Recorder::add(int line,std::unique_ptr<Statement> stmt) {
  stmt_pool[line] = std::move(stmt);
}

void Recorder::remove(int line) {
  stmt_pool.erase(line);
}

const Statement* Recorder::get(int line) const noexcept {
  auto it = stmt_pool.find(line);
  if (it != stmt_pool.end()) {
    return it->second.get();
  }else {
    return nullptr;
  }
}

bool Recorder::hasLine(int line) const noexcept {
  auto it = stmt_pool.find(line);
  return(it != stmt_pool.end());
}

void Recorder::clear() noexcept {
  stmt_pool.clear();
}

void Recorder::printLines() const {
  for (auto it = stmt_pool.begin(); it != stmt_pool.end(); ++it) {
    std::cout << it->second->text() << std::endl;
  }
}

int Recorder::nextLine(int line) const noexcept {
  for (auto it = stmt_pool.begin(); it != stmt_pool.end(); ++it) {
    if (it -> first > line) {
      return it -> first;
    }
  }
  return -1;
}

Recorder::~Recorder() {
  clear();
}