#include "../header/Core.h"
#include "../header/instructions.enums.h"
#include <iostream>
#include <cctype>

Core::Core(int id) : core_id(id) {}

int Core::getId() const {
    return core_id;
}

bool Core::isNumber(const std::string& arg) const {
    if (arg.empty())
        return false;

    size_t start = (arg[0] == '-') ? 1 : 0;
    for (size_t i = start; i < arg.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(arg[i])))
            return false;
    }

    return true;
}

int Core::resolveOperand(const std::string& arg, Program* program) const {
    if (isNumber(arg))
        return std::stoi(arg);

    if (program->hasRegister(arg))
        return program->getRegister(arg);

    if (program->getVariables().hasVariable(arg))
        return program->getVariables().getVariable(arg);

    return 0;
}

int Core::resolveJumpTarget(const std::string& arg, Program* program) const {
    if (isNumber(arg))
        return std::stoi(arg);

    auto& labels = program->getLabels();
    if (labels.count(arg))
        return labels[arg];

    return resolveOperand(arg, program);
}

Instruction_ Core::stringToEnum(const std::string& op) const {
    if (op == "mov") return Instruction_::mov;
    if (op == "add") return Instruction_::add;
    if (op == "sub") return Instruction_::sub;
    if (op == "mul") return Instruction_::mul;
    if (op == "div") return Instruction_::div_;
    if (op == "mod") return Instruction_::mod_;
    if (op == "inc") return Instruction_::inc;
    if (op == "dec") return Instruction_::dec;
    if (op == "and") return Instruction_::and_;
    if (op == "or")  return Instruction_::or_;
    if (op == "xor") return Instruction_::xor_;
    if (op == "not") return Instruction_::not_;
    if (op == "cmp") return Instruction_::cmp;
    if (op == "jmp") return Instruction_::jmp;
    if (op == "je")  return Instruction_::je;
    if (op == "jne") return Instruction_::jne;
    if (op == "jl")  return Instruction_::jl;
    if (op == "jle") return Instruction_::jle;
    if (op == "jg")  return Instruction_::jg;
    if (op == "jge") return Instruction_::jge;
    if (op == "print") return Instruction_::print;
    if (op == "push") return Instruction_::push;
    if (op == "pop") return Instruction_::pop;
    if (op == "label") return Instruction_::label;

    return Instruction_::print;
}

bool Core::executeInstruction(Instruction& instr, Program* program) {
    Instruction_ op = stringToEnum(instr.getOperation());
    auto args = instr.getArguments();
    bool jumpTaken = false;

    switch (op) {
    case mov: {
        if (args.size() < 2)
            break;

        int value = resolveOperand(args[1], program);
        if (program->getVariables().hasVariable(args[0]) ||
            !program->hasRegister(args[0])) {
            program->getVariables().setVariable(args[0], value);
        } else {
            program->setRegister(args[0], value);
        }
        break;
    }

    case add: {
        if (args.size() < 2)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.add_(current, resolveOperand(args[1], program));
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case sub: {
        if (args.size() < 2)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.sub_(current, resolveOperand(args[1], program));
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case mul: {
        if (args.size() < 2)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.mul_(current, resolveOperand(args[1], program));
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case div_: {
        if (args.size() < 2)
            break;

        int divisor = resolveOperand(args[1], program);
        if (divisor == 0) {
            std::cout << "Division by zero\n";
            break;
        }

        int current = resolveOperand(args[0], program);
        int result = alu.div_(current, divisor);
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case mod_: {
        if (args.size() < 2)
            break;

        int divisor = resolveOperand(args[1], program);
        if (divisor == 0)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.mod_(current, divisor);
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case inc: {
        if (args.empty())
            break;

        int current = resolveOperand(args[0], program);
        program->getVariables().setVariable(args[0], alu.inc_(current));
        break;
    }

    case dec: {
        if (args.empty())
            break;

        int current = resolveOperand(args[0], program);
        program->getVariables().setVariable(args[0], alu.dec_(current));
        break;
    }

    case and_: {
        if (args.size() < 2)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.and_(current, resolveOperand(args[1], program));
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case or_: {
        if (args.size() < 2)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.or_(current, resolveOperand(args[1], program));
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case xor_: {
        if (args.size() < 2)
            break;

        int current = resolveOperand(args[0], program);
        int result = alu.xor_(current, resolveOperand(args[1], program));
        program->getVariables().setVariable(args[0], result);
        break;
    }

    case not_: {
        if (args.empty())
            break;

        int current = resolveOperand(args[0], program);
        program->getVariables().setVariable(args[0], alu.not_(current));
        break;
    }

    case cmp: {
        if (args.size() < 2)
            break;

        alu.cmp_(resolveOperand(args[0], program), resolveOperand(args[1], program));
        break;
    }

    case jmp: {
        if (args.empty())
            break;

        program->setIp(resolveJumpTarget(args[0], program));
        jumpTaken = true;
        break;
    }

    case je: {
        if (args.empty())
            break;

        if (alu.je_()) {
            program->setIp(resolveJumpTarget(args[0], program));
            jumpTaken = true;
        }
        break;
    }

    case jne: {
        if (args.empty())
            break;

        if (alu.jne_()) {
            program->setIp(resolveJumpTarget(args[0], program));
            jumpTaken = true;
        }
        break;
    }

    case jl: {
        if (args.empty())
            break;

        if (alu.jl_()) {
            program->setIp(resolveJumpTarget(args[0], program));
            jumpTaken = true;
        }
        break;
    }

    case jle: {
        if (args.empty())
            break;

        if (alu.jle_()) {
            program->setIp(resolveJumpTarget(args[0], program));
            jumpTaken = true;
        }
        break;
    }

    case jg: {
        if (args.empty())
            break;

        if (alu.jg_()) {
            program->setIp(resolveJumpTarget(args[0], program));
            jumpTaken = true;
        }
        break;
    }

    case jge: {
        if (args.empty())
            break;

        if (alu.jge_()) {
            program->setIp(resolveJumpTarget(args[0], program));
            jumpTaken = true;
        }
        break;
    }

    case push: {
        if (args.empty())
            break;

        program->pushStack(resolveOperand(args[0], program));
        break;
    }

    case pop: {
        if (args.empty() || program->stackEmpty())
            break;

        program->getVariables().setVariable(args[0], program->popStack());
        break;
    }

    case print: {
        if (args.empty())
            break;
        
        std::cout << resolveOperand(args[0], program) << std::endl;
        break;
    }

    case label:
        break;

    default:
        break;
    }

    return jumpTaken;
}

bool Core::executeQuantum(Program* program, int quantum) {
    for (int i = 0; i < quantum; ++i) {
        if (program->isFinished())
            return true;

        Instruction& instr = program->getCurrentInstruction();
        bool jumpTaken = executeInstruction(instr, program);

        if (!jumpTaken)
            program->setIp(program->getIp() + 1);
    }

    return program->isFinished();
}
