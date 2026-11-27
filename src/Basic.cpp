#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      // TODO: The main function.
      // TODO: The main function.
      auto token = lexer.tokenize(line);
      if (token.peek()->type == TokenType::RUN) {
        program.run();
        continue;
      }else if (token.peek()->type == TokenType::LIST) {
        program.list();
        continue;
      }else if (token.peek()->type == TokenType::CLEAR) {
        program.clear();
        continue;
      }else if (token.peek()->type == TokenType::QUIT) {
        program.programEnd();
        return 0;
      }
      auto parse = parser.parseLine(token,line);
      auto number = parse.getLine();
      auto stmt = parse.fetchStatement();
      if (number.has_value()) {
        if (stmt == nullptr) {
          program.removeStmt(number.value());
        }else {
          try {
            program.addStmt(number.value(),stmt);
          }catch (const BasicError& e) {
            delete stmt;
            throw;
          }
        }
      }else {
        try {
          program.execute(stmt);
        }catch (const BasicError& e) {
          delete stmt;
          throw;
        }
        delete stmt;
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}