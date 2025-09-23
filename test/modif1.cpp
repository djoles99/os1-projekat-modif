//
// Created by os on 9/23/25.
//
#include "../h/syscall_cpp.hpp"

#include "modif1.hpp"
#include "printing.hpp"
#include "../h/tcb.hpp"
static volatile bool finished[10] = {false, false, false, false, false, false, false, false, false, false};

void some_func(void *i) {
    printString("\nFunc start\n");
    for (int j = 0; j < 100; j++) {
        printInt((long) i);
        printString("Func work 1/2\t");
        printInt(j);
        printString("\n");
    }
    Thread::dispatch();
    for (int j = 0; j < 100; j++) {
        printInt((long) i);
        printString("Func work 2/2\t");
        printInt(100+j);
        printString("\n");
    }
    printString("Func end\n");
    finished[(long)i] = true;
}

void modif1() {
    TCB::SetMaximumThreads(7);
    Thread* ts[10];
    for (long i = 0; i < 10; i++) {
        ts[i] = new Thread(some_func, (void*)i);
    }
    while (!(finished[0] && finished[1] && finished[2] && finished[3] && finished[4] &&
            finished[5] && finished[6] && finished[7] && finished[8] && finished[9])) {
        Thread::dispatch();
    }

    for (auto thread: ts) { delete thread; }
}
