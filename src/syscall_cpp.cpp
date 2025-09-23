#include "../h/syscall_cpp.hpp"
#include "../h/syscall_c.h"
#include "../h/tcb.hpp"


// ==================== Threads ====================

Thread::Thread() {
    thread_create(&myHandle, nullptr, nullptr);
    myHandle->cppThread = this;
}

Thread::Thread(void(*b)(void*), void*a) {
    body = b;
    arg = a;
    thread_create2(&myHandle, body, arg);
    myHandle->cppThread = this;
}

Thread::~Thread() { delete myHandle; }

int Thread::start() {
    Scheduler::put(myHandle);
    return 0;
}

void Thread::join() {
    if (myHandle) thread_join(&myHandle);
}

void Thread::dispatch() { thread_dispatch(); }

int Thread::sleep(time_t) { return 0; }

// void Thread::thrdWrapper(void *thread ) {
//     if(thread!=nullptr) ((Thread* )thread)->run();
// }

// ==================== Sems ====================
Semaphore::Semaphore(unsigned init) { sem_open(&myHandle, init); }

Semaphore::~Semaphore() { sem_close(myHandle); }

int Semaphore::wait() { return sem_wait(myHandle); }

int Semaphore::signal() { return sem_signal(myHandle); }

int Semaphore::timedWait(time_t t) { return sem_timedwait(myHandle, t); }

int Semaphore::tryWait() { return sem_trywait(myHandle); }

// ==================== Other ====================
PeriodicThread::PeriodicThread (time_t t) { period = t; }
void PeriodicThread::terminate() { }
void Console::putc(char c) { ::putc(c); }
char Console::getc() { return ::getc(); }
