#ifndef _SYSCALL_C_H
#define _SYSCALL_C_H

#include "../lib/hw.h"

class TCB;
class Sem;

void* mem_alloc(size_t sz); //0x01
int mem_free(void* addr); //0x02
size_t mem_get_free_space(); //0x03
size_t mem_get_largest_free_block(); //0x04
const uint64 MEM_ALLOC_ = 0x01;
const uint64 MEM_FREE_ = 0x02;
const uint64 MEM_GET_FREE_SPACE_ = 0x03;
const uint64 MEM_GET_LARGEST_FREE_BLOCK_ = 0x04;

typedef TCB* thread_t;
int thread_create(thread_t* handle, void(*start_routine)(void*), void*arg); //0x11
int thread_create2(thread_t* handle, void(*start_routine)(void*), void*arg); //0x17
int thread_exit(); //0x12
void thread_dispatch(); //0x13
// void thread_join(thread_t handle); //0x14
const uint64 THREAD_CREATE_ = 0x11;
const uint64 THREAD_CREATE2_ = 0x17;
const uint64 THREAD_EXIT_ = 0x12;
const uint64 THREAD_DISPATCH_ = 0x13;
// const uint64 THREAD_JOIN_ = 0x14;

typedef Sem* sem_t;
int sem_open(sem_t* handle, unsigned init); //0x21
int sem_close(sem_t handle); //0x22
int sem_wait(sem_t id); //0x23
int sem_signal(sem_t id); //0x24
int sem_timedwait(sem_t id, time_t timeout); //0x25
int sem_trywait(sem_t id); //0x26
const uint64 SEM_OPEN_ = 0x21;
const uint64 SEM_CLOSE_ = 0x22;
const uint64 SEM_WAIT_ = 0x23;
const uint64 SEM_SIGNAL_ = 0x24;
const uint64 SEM_TIMED_WAIT_ = 0x25;
const uint64 SEM_TRY_WAIT_ = 0x26;

typedef unsigned long time_t;
int time_sleep(time_t); //0x31
const uint64 TIME_SLEEP_ = 0x31;
void e_call();
const int EOF = -1;
char getc(); //0x41
void putc(char); //0x42
const uint64 E_CALL_ = 0x39;
const uint64 GET_C_ = 0x41;
const uint64 PUT_C_ = 0x42;

#endif // _SYSCALL_C_H
