#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "compiler/parser.h"
#include "core/program.h"


class Generator {
    Program out;
    std::unordered_map<std::string, size_t> funcAddr;
    std::unordered_map<std::string, uint8_t> vars;
    size_t top = 0;

    size_t emit(Instruction ins) {
        out.code.push_back(ins);
        return out.code.size() - 1;
    }

    void genFunc(const ast::Func &f) {
        funcAddr[f.name] = out.code.size();
        vars.clear();
        top = 0;
        genBlock(*f.body);
        emit(Instruction::ABC(RET, 0));
    }

    void genBlock(const ast::Block &b) {
        for (const auto &s : b.body) {
            genStmt(*s);
        }
    }

    void genStmt(const ast::Stmt &s) {
        if (auto *e = dynamic_cast<const ast::ExprStmt *>(&s)) {
            genExpr(*e->expr);
            return;
        }
        if (auto *e = dynamic_cast<const ast::Define *>(&s)) {
            uint8_t rv = genExpr(*e->value);
            uint8_t rr = top++;

            emit(Instruction::ABC(MV, rr, rv));

            if (vars.count(e->name)) {
                throw std::runtime_error("line " + std::to_string(e->line) + ": variable '" + e->name + "' already declared");
            }

            vars[e->name] = rr;

            return;
        }
        if (auto *e = dynamic_cast<const ast::Assign *>(&s)) {
            uint8_t rt = genExpr(*e->target);
            uint8_t rv = genExpr(*e->value);

            emit(Instruction::ABC(MV, rt, rv));

            return;
        }
        if (auto *e = dynamic_cast<const ast::If *>(&s)) {
            uint8_t rc = genExpr(*e->cond);
            size_t jz = emit(Instruction::AD(JZ, rc, 0));

            genBlock(*e->then);

            if (!e->elseBranch) {
                out.code[jz] = Instruction::AD(JZ, rc, static_cast<int32_t>(out.code.size()));
                return;
            }

            size_t jmp = emit(Instruction::AD(JMP, 0, 0));
            out.code[jz] = Instruction::AD(JZ, rc, static_cast<int32_t>(out.code.size()));

            genStmt(*e->elseBranch);
            out.code[jmp] = Instruction::AD(JMP, 0, static_cast<int32_t>(out.code.size()));

            return;
        }

        if (auto *e = dynamic_cast<const ast::For *>(&s)) {
            if (e->init) {
                genStmt(*e->init);
            }

            size_t start = out.code.size();
            uint8_t rc = genExpr(*e->cond);
            size_t jz = emit(Instruction::AD(JZ, rc, 0));

            genBlock(*e->body);
            if (e->step) {
                genStmt(*e->step);
            }
            emit(Instruction::AD(JMP, 0, static_cast<int32_t>(start)));

            out.code[jz] = Instruction::AD(JZ, rc, static_cast<int32_t>(out.code.size()));
            return;
        }

        if (auto *e = dynamic_cast<const ast::Block *>(&s)) {
            genBlock(*e);
            return;
        }

        throw std::runtime_error("statement not supported yet");
    }

    uint8_t genExpr(const ast::Expr &e) {
        if (auto *lit = dynamic_cast<const ast::IntLit *>(&e)) {
            uint8_t r = top++;
            emit(Instruction::AD(LI, r, static_cast<int32_t>(lit->value)));
            return r;
        }
        if (auto *call = dynamic_cast<const ast::Call *>(&e)) {
            auto *name = dynamic_cast<const ast::Ident *>(call->callee.get());
            if (name) {
                if (name->name == "print") {

                    uint8_t r = 0;
                    for (const auto &arg : call->args) {
                        r = genExpr(*arg);
                        emit(Instruction::ABC(PR, r));
                    }
                    return r;
                } else if (name->name == "input") {
                    uint8_t r = top++;
                    emit(Instruction::ABC(IN, r));
                    return r;
                }
            }
        }
        if (auto *ident = dynamic_cast<const ast::Ident *>(&e)) {
            auto it = vars.find(ident->name);
            if (it == vars.end()) {
                throw std::runtime_error("line " + std::to_string(ident->line) +  ": unknown variable '" + ident->name + "'");
            }
            return it->second;
        }

        if (auto *bin = dynamic_cast<const ast::Binary *>(&e)) {
            uint8_t rleft = genExpr(*bin->left);
            uint8_t rright = genExpr(*bin->right);

            uint8_t rr = top++;

            switch (bin->op) {
            case TokenType::Add:
                emit(Instruction::ABC(ADD, rr, rleft, rright));
                break;
            case TokenType::Sub:
                emit(Instruction::ABC(SUB, rr, rleft, rright));
                break;
            case TokenType::Mul:
                emit(Instruction::ABC(MUL, rr, rleft, rright));
                break;
            case TokenType::Quo:
                emit(Instruction::ABC(DIV, rr, rleft, rright));
                break;
            case TokenType::Rem:
                emit(Instruction::ABC(MOD, rr, rleft, rright));
                break;

            case TokenType::Eql:
                emit(Instruction::ABC(EQ, rr, rleft, rright));
                break;
            case TokenType::Lss:
                emit(Instruction::ABC(LT, rr, rleft, rright));
                break;
            case TokenType::Leq:
                emit(Instruction::ABC(LE, rr, rleft, rright));
                break;
            case TokenType::Gtr:
                emit(Instruction::ABC(LT, rr, rright, rleft));
                break;
            case TokenType::Geq:
                emit(Instruction::ABC(LE, rr, rright, rleft));
                break;

            default:
                throw std::runtime_error("line " + std::to_string(bin->line) + ": operator not supported yet");
            }

            return rr;
        }

        throw std::runtime_error("expression not supported yet");
    }

public:
    Program generate(const ast::Module &module) {
        out = {};
        funcAddr.clear();

        size_t callMain = emit(Instruction::AD(CALL, 0, 0));
        emit(Instruction::ABC(STP, 0));

        for (const auto &f : module.funcs) {
            genFunc(*f);
        }

        auto it = funcAddr.find("main");
        if (it == funcAddr.end()) {
            throw std::runtime_error("function 'main' not found");
        }
        out.code[callMain] = Instruction::AD(CALL, 0, static_cast<int32_t>(it->second));

        return out;
    }
};
