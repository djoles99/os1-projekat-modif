#include "../h/tcb.hpp"
#include "../h/syscall_c.h"
#include "../h/riscv.hpp"

TCB *TCB::running = nullptr;
int TCB::timeSliceCounter = 0;
long TCB::gPid = 0;
long TCB::tcbCount = 0;
List<TCB> TCB::blockedThrs;
int TCB::maxThrds = 5;
int TCB::currThreads = -1;

void TCB::SetMaximumThreads(int num_of_threads) {
    maxThrds = num_of_threads;
}

TCB *TCB::createThread(TCB::Body body, void* arg) {
    TCB* thr = new TCB(body, arg);
    if(!thr->isMain()) {
        if (currThreads >= maxThrds) {
            blockedThrs.addFirst(thr);
        }
        else {
            Scheduler::put(thr);
        }
        currThreads++;
    }
    return thr;
}

void TCB::yield() {
    uint64 op = THREAD_DISPATCH_; // 0x13
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
}

void TCB::dispatch() {
    TCB *old = running;
    if (!old->isFinished() && !old->isBlocked()) { Scheduler::put(old); }
    running = Scheduler::get();
    running->isMain() ? Riscv::ms_sstatus(Riscv::SSTATUS_SPP) : Riscv::mc_sstatus(Riscv::SSTATUS_SPP);
    TCB::contextSwitch(&old->context, &running->context);
}

int TCB::exit() {
    if(running->isFinished()) return -1;
    running->setFinished(true);
    // TCB*t = running;
    dispatch();
    // delete t;
    return 0;
}

void TCB::threadWrapper() {
    Riscv::popSppSpie();
    running->isMain() ? running->cppThread->run() : running->body(running->arg);
    running->setFinished(true);
    currThreads--;
    if (!blockedThrs.isEmpty()) {
        Scheduler::put(blockedThrs.removeLast());
    }
    tcbCount--;
    TCB::yield();
}

