#include "../h/syscall_c.h"
#include "../h/riscv.hpp"
//#include "../h/print.hpp"


void *mem_alloc(size_t sz) {
    uint64 res, op = MEM_ALLOC_;
    size_t size = sz; // (sz + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    __asm__ volatile ("mv a1, %[s]" : : [s] "r" (size));
    __asm__ volatile ("mv a0, %[o]" : : [o] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[r], a0" : [r] "=r" (res));

    return (void*) res;
}

int mem_free(void *addr) {
    uint64 res, op = MEM_FREE_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (addr));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

size_t mem_get_free_space() {
    uint64 res, op = MEM_GET_FREE_SPACE_;
    __asm__ volatile ("mv a0, %[o]" : : [o] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[r], a0" : [r] "=r" (res));

    return res;
}

size_t mem_get_largest_free_block() {
    uint64 res, op = MEM_GET_LARGEST_FREE_BLOCK_;
    __asm__ volatile ("mv a0, %[o]" : : [o] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[r], a0" : [r] "=r" (res));

    return res;
}

int thread_create(thread_t *handle, void (*start_routine)(void *), void *arg) {
    uint64 volatile res;
    uint64 volatile op = THREAD_CREATE_;
//    void* stack;
//    stack = new uint64[DEFAULT_STACK_SIZE/4];
//    __asm__ volatile ("mv a7, %[x]" : : [x] "r" (stack));
    __asm__ volatile ("mv a6, %[x]" : : [x] "r" (arg));
    __asm__ volatile ("mv a2, %[x]" : : [x] "r" (start_routine));
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (handle));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");//  a0???
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int thread_create2(thread_t *handle, void (*start_routine)(void *), void *arg) {
    uint64 volatile res;
    uint64 volatile op = THREAD_CREATE2_;
//    void* stack;
//    stack = new uint64[DEFAULT_STACK_SIZE/4];
//    __asm__ volatile ("mv a7, %[x]" : : [x] "r" (stack));
    __asm__ volatile ("mv a6, %[x]" : : [x] "r" (arg));
    __asm__ volatile ("mv a2, %[x]" : : [x] "r" (start_routine));
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (handle));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");//  a0???
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int thread_exit() {
    uint64 res, op = THREAD_EXIT_;
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

void thread_dispatch() {
    uint64 op = THREAD_DISPATCH_;
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
}

void thread_join(thread_t *hndl) {
    uint64 op = THREAD_JOIN_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (hndl));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
}

int sem_open(sem_t *handle, unsigned int init) {
    uint64 res, op = SEM_OPEN_;
    __asm__ volatile ("mv a2, %[x]" : : [x] "r" (init));
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (handle));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int sem_close(sem_t handle) {
    uint64 res, op = SEM_CLOSE_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (handle));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int sem_wait(sem_t id) {
    uint64 res, op = SEM_WAIT_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (id));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int sem_signal(sem_t id) {
    uint64 res, op = SEM_SIGNAL_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (id));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int sem_timedwait(sem_t id, time_t timeout) {
    // uint64 res, op = SEM_TIMED_WAIT_;
    // __asm__ volatile ("mv a2, %[x]" : : [x] "r" (timeout));
    // __asm__ volatile ("mv a1, %[x]" : : [x] "r" (id));
    // __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    // __asm__ volatile ("ecall");
    // //
    // __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    // return res;
    return 0;
}

int sem_trywait(sem_t id) {
    uint64 res, op = SEM_TRY_WAIT_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (id));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    return res;
}

int time_sleep(time_t tt) {
    // uint64 res, op = TIME_SLEEP_;
    // __asm__ volatile ("mv a1, %[x]" : : [x] "r" (tt));
    // __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    // __asm__ volatile ("ecall");
    // //
    // __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));

    // return res;
    return 0;
}

char getc() {
    uint64 op = GET_C_;
    char res;
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
    //
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (res));
//    res = __getc();
    return res;
}

void putc(char c) {
    uint64 op = PUT_C_;
    __asm__ volatile ("mv a1, %[x]" : : [x] "r" (c));
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
//    __putc(c);
}

void e_call() {
    uint64 op = E_CALL_;
    __asm__ volatile ("mv a0, %[x]" : : [x] "r" (op));
    __asm__ volatile ("ecall");
}
