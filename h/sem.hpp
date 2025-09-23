#ifndef _SEMAPHORE_HPP
#define _SEMAPHORE_HPP

#include "../h/syscall_c.h"
#include "../h/list.hpp"

class Sem {
    int val;
    bool openn;
    List<TCB> blockedTCBs;
public:
    Sem (int init=1) {
        this->val = init;
        openn = true;
    }
    ~Sem();
    static Sem* open(unsigned int);
    int close();
    int signal();
    int wait();
    int try_wait();
    int timed_wait();
    bool isOpen() const { return openn; }
    void setOpen(bool o) { this->openn = o; }
};

#endif // _SEMAPHORE_HPP
