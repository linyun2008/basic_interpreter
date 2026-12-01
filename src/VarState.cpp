#include "VarState.hpp"

#include <algorithm>

#include "utils/Error.hpp"

void VarState::setValue(const std::string& name, int value) {
  values_.back()[name] = value;
}

int VarState::getValue(const std::string& name) const {
  int ans = 0;
  bool tag = false;
  for (int i = 0; i < values_.size(); ++i) {
    auto it = values_[i].find(name);
    if (it != values_[i].end()) {
      ans = it->second;
      tag = true;
    }
  }
  if (tag) {
    return ans;
  }
  throw BasicError("VARIABLE NOT DEFINED");
}

void VarState::clear() {
  values_.clear();
  values_.push_back({});
}

void VarState::indent() {
  values_.push_back({});
}

void VarState::dedent() {
  if (values_.size() == 1) {
    throw BasicError("SCOPE UNDERFLOW");
  }
  values_.pop_back();
}