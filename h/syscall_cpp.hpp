#ifndef _SYSCALL_CPP_HPP
#define _SYSCALL_CPP_HPP

#include "syscall_c.h"

// void* ::operator new(size_t);
// void ::operator delete (void*);

class Thread {
    thread_t myHandle;
    void(*body)(void*);
    void* arg;
    friend class TCB;
    static void thrdWrapper(void* t) {
        if(t) ((Thread*) t)->run();
    }
protected:
    Thread();
    virtual void run(){}
public:
    Thread(void (*body) (void*), void* arg);
    virtual ~Thread();
    int start();
    static void dispatch();
    static int sleep(time_t);
    void join();
};

class Semaphore {
    sem_t myHandle;
public:
    Semaphore(unsigned init=1);
    virtual ~Semaphore();
    int wait();
    int signal();
    int timedWait(time_t);
    int tryWait();
};

class PeriodicThread : public Thread {
    time_t period;
protected:
    PeriodicThread(time_t period);
    virtual void periodicActivation(){}
public:
    void terminate();
};

class Console {
public:
    static void putc(char c);
    static char getc();
};



#endif //_SYSCALL_CPP_HPP
