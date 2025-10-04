#include "../h/sem.hpp"
#include "../h/tcb.hpp"
#include "../test/printing.hpp"

Sem::~Sem() { close(); }

Sem* Sem::open(unsigned int i) { return new Sem(i); }

int Sem::close(){
    if(isOpen()) {
        while (!blockedTCBs.isEmpty()) {
            TCB* t = blockedTCBs.removeFirst();
            t->setFinished(false);
            Scheduler::put(t);
        }
        setOpen(false);
        return 0;
    }
    return -1;
}

int Sem::wait() {
    if(isOpen()) {
        if (val <= 0) {
//            printInt(TCB::tcbCount);
//            printInt(blockedTCBs.getSize());
//            printString("\n");
//            if (TCB::tcbCount - 2 == blockedTCBs.getSize()) {
//                signal();
//                return 1;
//            }
            TCB::running->setBlocked(true);
            blockedTCBs.addLast(TCB::running);
            TCB::dispatch();
        } else {
            --val;
        }
        return 0;
    }
    return -1;
}

int Sem::signal() {
    if(isOpen()) {
        if (!blockedTCBs.isEmpty()) {
            TCB* t = blockedTCBs.removeFirst();
            t->setBlocked(false);
            Scheduler::put(t);
        } else {
            ++val;
        }
        return 0;
    }
    return -1;
}

// int Sem::try_wait() {
//     if(isOpen()){
//         if(val > 0) {
//             --val;
//             return 0;
//         }
//         return 1;
//     }
//     return -1;
// }

//