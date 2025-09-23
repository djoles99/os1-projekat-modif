#ifndef _TCB_HPP
#define _TCB_HPP

#include "../lib/hw.h"
#include "../h/scheduler.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/syscall_cpp.hpp"

class Thread;
typedef TCB* thread_t;

// Thread Control Block
class TCB {
public:
    static void SetMaximumThreads(int num_of_threads);
    using Body = void (*)(void*);
    static List<TCB> blockedThrs;
    static int timeSliceCounter;
    static int maxThrds;
    static int currThreads;
    static long gPid;
    static long tcbCount;
    ~TCB() {
        MemoryAllocator::mem_free(stack);
    }
    bool isFinished() const { return finished; }
    void setFinished(bool value) { finished = value; }
    bool isBlocked() const { return blocked; }
    void setBlocked(bool value) { blocked = value; }
    bool isMain() const { return main; }
    long getPid() const { return myPid; }
    uint64 getTimeSlice() const { return timeSlice; }
    static TCB *createThread(TCB::Body body, void* arg);
    static void yield();
    static void dispatch();
    static int exit();
    static TCB *running;
    Thread* cppThread;
private:
    TCB(Body body, void* arg) :
        body(body),
        arg(arg),
        stack(new uint64[STACK_SIZE]),
        context({
            (uint64) &threadWrapper,
            stack != nullptr ? (uint64) &stack[STACK_SIZE] : 0
        }),
        timeSlice(DEFAULT_TIME_SLICE),
        finished(false),
        blocked(false),
        main(body == nullptr),
        myPid(gPid++)
    {
        tcbCount++;
    }
    
    struct Context {
        uint64 ra;
        uint64 sp;
    };
    Body body;
    void* arg;
    uint64 *stack;
    Context context;
    uint64 timeSlice;
    bool finished;
    bool blocked;
    bool main;
    long myPid;
    friend class Riscv;
    static void threadWrapper();
    static void contextSwitch(Context *oldContext, Context *newContext);
    static uint64 constexpr STACK_SIZE = DEFAULT_STACK_SIZE/4;
    static uint64 constexpr TIME_SLICE = 2;
};

#endif // _TCB_HPP
