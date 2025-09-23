//
// Created by os on 9/23/25.
//

#include "modif2.hpp"
#include "../h/syscall_cpp.hpp"
#include "printing.hpp"

bool finishedA = false;
bool finishedB = false;

class WorkerA: public Thread
{
    void mod_fun_A(void* arg);
public:
    WorkerA():Thread() {}

    void run() override
    {
        mod_fun_A(nullptr);
    }
};

class WorkerB: public Thread
{
    void mod_fun_B(void* arg);
public:
    WorkerB():Thread() {}

    void run() override
    {
        mod_fun_B(nullptr);
    }
};

void WorkerA::mod_fun_A(void *arg)
{
    for (uint64 i = 0; i < 10; i++)
    {
        printString("A: i=");
        printInt(i);
        printString("\n");

        for (uint64 j = 0; j < 10000; j++)
        {
            for (uint64 k = 0; k < 30000; k++)
            {
                /* busy wait */
            }

            thread_dispatch();
        }
    }

    printString("A finished!\n");
    finishedA = true;
}

void WorkerB::mod_fun_B(void *arg)
{
    for (uint64 i = 0; i < 16; i++)
    {
        printString("B: i=");
        printInt(i);
        printString("\n");

        for (uint64 j = 0; j < 10000; j++)
        {
            for (uint64 k = 0; k < 30000; k++)
            {
                /* busy wait */
            }

            thread_dispatch();
        }
    }

    printString("B finished!\n");
    finishedB = true;
    thread_dispatch();
}

void modif2() {

    Thread* threads[2];

    threads[0] = new WorkerA();
    printString("ThreadA created\n");

    threads[1] = new WorkerB();
    printString("ThreadB created\n");

    for(int i = 0; i < 2; i++)
        threads[i]->start();

    threads[0]->join(); // Blokiraj main nit(u ovom slucaju) dok se nit 0 ne zavrsi
    threads[1]->join(); // Blokiraj main nit(u ovom slucaju) dok se nit 1 ne zavrsi

    for (auto thread: threads)
        delete thread;

    printString("Main Stopped\n");
}