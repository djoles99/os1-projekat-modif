#include "../lib/console.h"
#include "../h/riscv.hpp"
#include "../h/syscall_c.h"
#include "../h/tcb.hpp"
#include "../test/printing.hpp"
#include "../h/syscall_cpp.hpp"

extern void userMain();

int main() {
    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);
    TCB *main;
    thread_create(&main, nullptr, nullptr);
    TCB::running = main;

    e_call();
    TCB* myThread;
    thread_create(&myThread, reinterpret_cast<void(*)(void*)>(userMain), nullptr);

    while(!myThread->isFinished()) {
       thread_dispatch();
    }
    return 0;
}



