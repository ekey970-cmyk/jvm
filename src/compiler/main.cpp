#include <fstream>
#include <iostream>
#include <sstream>

#include "compiler/generator.h"
#include "compiler/lexer.h"
#include "compiler/parser.h"
#include "core/vm.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "usage: compiler <file>\u005cn";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "cannot open " << argv[1] << "\u005cn";
        return 1;
    }
    std::stringstream buf;
    buf << file.rdbuf();

    try {
        ast::Module module = Parser(Lexer(buf.str()).tokenize()).parse();
        Program program = Generator().generate(module);
        VM(program).run();
    } catch (const ParseError &e) {
        std::cerr << "parse error: " << e.what() << "\u005cn";
        return 1;
    } catch (const VMError &e) {
        std::cerr << "runtime error at " << e.getPc() << ": " << e.what() << "\u005cn";
        return 1;
    } catch (const std::exception &e) {
        std::cerr << "error: " << e.what() << "\u005cn";
        return 1;
    }
    return 0;
}
