#include "../header/VirtualMachine.h"
#include "../header/FileHandler.h"
#include "../header/segments/CodeSegment.h"
#include "../header/segments/StackSegment.h"
#include <iostream>

VirtualMachine::VirtualMachine() {
    ram = new RAM();
    os = new OperatingSystem();
    cpu = new CPU(1);
}

VirtualMachine::VirtualMachine(int core_count) {
    ram = new RAM();
    os = new OperatingSystem();
    cpu = new CPU(core_count);
}

VirtualMachine::~VirtualMachine() {
    os->requestShutdown();

    for (auto& thread : threads) {
        thread.join();
    }

    delete cpu;
    delete os;
    delete ram;
}

int VirtualMachine::addProgram(const std::string& path) {
    try {
        std::string sourceCode = FileHandler::readFile(path);
        std::cout << "file " << path << " opened successfully!!" << std::endl;

        Program program;
        program.setSourceCode(sourceCode);
        ram->addProgram(program);

        return ram->getLastIndex();
    } catch (const std::exception& ex) {
        std::cerr << "[VM Error] " << ex.what() << std::endl;
        return -1;
    }
}

void VirtualMachine::load() {
    CodeSegment* codeSegment = ram->getCodeSegment();
    StackSegment* stackSegment = ram->getStackSegment();

    for (Program* program : ram->getMemory()) {
        if (!program)
            continue;

        program->compile();

        program->setCodeOffset(codeSegment->size());
        for (const Instruction& instr : program->getInstructions()) {
            codeSegment->addInstruction(instr);
        }

        stackSegment->loadVariables(program->getVariables());
        program->setRam(ram);

        os->createProcess(program);
    }
}

void VirtualMachine::run() {
    std::cout << "VM starting with " << cpu->coreCount() << " cores..." << std::endl;

    PlatformThread osScheduler([this]() {
        os->schedulerLoop();
    });

    threads.reserve(static_cast<size_t>(cpu->coreCount()));

    for (int i = 0; i < cpu->coreCount(); ++i) {
        threads.emplace_back([this, i]() {
            Core* core = cpu->getCore(i);
            if (!core)
                return;

            while (os->hasWork()) {
                Program* program = os->getNextProgram();
                if (!program) {
                    platformYield();
                    continue;
                }

                bool finished = core->executeQuantum(program, 10);

                if (finished)
                    os->markFinished(program);
                else
                    os->returnProgram(program);
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }
}
