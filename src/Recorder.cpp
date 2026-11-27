// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include <iostream>
#include <map>
void Recorder::add(int line,Statement* stmt) {
  auto it = stmt_pool.find(line);
  if (it != stmt_pool.end()) {
    delete it->second;
  }
  stmt_pool[line] = stmt;
}

void Recorder::remove(int line) {
  auto it = stmt_pool.find(line);
  if (it != stmt_pool.end()) {
    delete it->second;
    stmt_pool.erase(it);
  }
}

const Statement* Recorder::get(int line) const noexcept {
  auto it = stmt_pool.find(line);
  if (it != stmt_pool.end()) {
    return it->second;
  }else {
    return nullptr;
  }
}

bool Recorder::hasLine(int line) const noexcept {
  auto it = stmt_pool.find(line);
  return(it != stmt_pool.end());
}

void Recorder::clear() noexcept {
  for (auto it = stmt_pool.begin(); it != stmt_pool.end(); ++it) {
    delete it->second;
  }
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