#include "../h/riscv.hpp"
#include "../h/tcb.hpp"
#include "../lib/console.h"
#include "../h/syscall_c.h"
#include "../h/MemoryAllocator.hpp"
#include "../test/printing.hpp"
#include "../h/sem.hpp"


void Riscv::popSppSpie() {
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("sret");
}

void Riscv::handleSupervisorTrap() {

    uint64 a0code;
    __asm__ volatile ("mv %[x], a0" : [x] "=r" (a0code));
    uint64 a1arg;
    __asm__ volatile ("mv %[x], a1" : [x] "=r" (a1arg));
    uint64 a2arg;
    __asm__ volatile ("mv %[x], a2" : [x] "=r" (a2arg));
    uint64 a3arg;
    __asm__ volatile ("mv %[x], a6" : [x] "=r" (a3arg));
    uint64 scause = r_scause();
    if(scause == 0x0000000000000008UL || scause == 0x0000000000000009UL) {
        // interrupt: no; cause code: environment call from U-mode(8) or S-mode(9)
        uint64 sepc = r_sepc() + 4;
        uint64 sstatus = r_sstatus();
        switch (a0code) {
            case MEM_ALLOC_: {// 0x01:
                void* res = MemoryAllocator::mem_alloc(a1arg);
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case MEM_FREE_: {// 0x02
                void* addr = (void*) a1arg;
                int res = MemoryAllocator::mem_free(addr);
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case MEM_GET_FREE_SPACE_: {// 0x03:
                uint64 res = MemoryAllocator::get_free_space();
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case MEM_GET_LARGEST_FREE_BLOCK_: {// 0x04:
                uint64 res = MemoryAllocator::get_largest_free_block();
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case THREAD_CREATE_: {// 0x11
                auto handle = (TCB**) a1arg;
                void (*start_routine)(void*);
                start_routine=reinterpret_cast<void(*)(void*)>(a2arg);
                auto arg=(void* )a3arg;
//                auto stk = (uint64*)a4arg;//new uint64[STACK_SIZE]
                *handle = TCB::createThread(start_routine, arg);
                int res = (*handle) ? 0 : -1;
//                if(*handle != nullptr) res = 0;
//                else res = -1;
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case THREAD_CREATE2_: {// 0x17
                auto handle = (TCB**) a1arg;
                void (*start_routine)(void*);
                start_routine=reinterpret_cast<void(*)(void*)>(a2arg);
                auto arg=(void* )a3arg;
//                auto stk = (uint64*)a4arg;//new uint64[STACK_SIZE]
                *handle = TCB::createThread2(start_routine, arg);
                int res = (*handle) ? 0 : -1;
//                if(*handle != nullptr) res = 0;
//                else res = -1;
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case THREAD_EXIT_: {// 0x12
                uint64 res = TCB::exit();
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case THREAD_DISPATCH_: {// 0x13
                TCB::dispatch();
                break;
            }
            case THREAD_JOIN_: {// 0x14
                auto handle = (TCB**) a1arg;
                TCB::join(handle);
                break;
            }
            case SEM_OPEN_: {// 0x21
                auto init = (unsigned int) a2arg;
                auto handle = (sem_t*) a1arg;
                *handle = Sem::open(init);
                uint64 res = (*handle) ? 0 : -1;
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+21)/2));
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case SEM_CLOSE_: {// 0x22
                auto handle = (sem_t) a1arg;
                uint64 res = handle ? handle->close() : -1;
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+22)/2));
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case SEM_WAIT_: {// 0x23
                auto handle = (sem_t) a1arg;
                uint64 res = handle ? handle->wait() : -1;
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+23)/2));
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case SEM_SIGNAL_: {// 0x24
                auto handle = (sem_t) a1arg;
                uint64 res = handle ? handle->signal() : -1;
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+24)/2));
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
//             case SEM_TIMED_WAIT_: {// 0x25
//                 uint64 res = 0;
// //                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+25)/2));
//                 __asm__ volatile ("mv a0, %0" : : "r" (res));
//                 __asm__ volatile ("sd a0, 80(s0)");
//                 break;
//             }
            case SEM_TRY_WAIT_: {// 0x26
                uint64 res = 0;
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+26)/2));
                __asm__ volatile ("mv a0, %0" : : "r" (res));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
//             case TIME_SLEEP_: {// 0x31
//                 uint64 res = 0;
// //                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+31)/2));
//                 __asm__ volatile ("mv a0, %0" : : "r" (res));
//                 __asm__ volatile ("sd a0, 80(s0)");
//                 break;
//             }
            case GET_C_: {// 0x41
                char gc = __getc();
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+41)/2));
                __asm__ volatile ("mv a0, %0" : : "r" (gc));
                __asm__ volatile ("sd a0, 80(s0)");
                break;
            }
            case PUT_C_: {// 0x42
                auto pc = (char) a1arg;
                __putc(pc);
//                __asm__ volatile ("mv a0, %[x]" : : [x] "r" ((a0code+42)/2));
                break;
            }
            default: break;
        }
        // TCB::timeSliceCounter = 0;
        // TCB::dispatch();
        w_sepc(sepc);
        w_sstatus(sstatus);

    } else if (scause == 0x8000000000000001UL) {
        // interrupt: yes; cause code: supervisor software interrupt (CLINT; machine timer interrupt)
        mc_sip(SIP_SSIP);
//        TCB::timeSliceCounter++;
//        if (TCB::timeSliceCounter >= TCB::running->getTimeSlice())
//        {
//            uint64 volatile sepc = r_sepc();
//            uint64 volatile sstatus = r_sstatus();
//            TCB::timeSliceCounter = 0;
//            TCB::dispatch();
//            w_sstatus(sstatus);
//            w_sepc(sepc);
//        }
    } else if (scause == 0x8000000000000009UL) {
        // interrupt: yes; cause code: supervisor external interrupt (PLIC; could be keyboard)
        console_handler();
    } else {
        // unexpected trap cause
        // printString2("\nscause:"); printInteger2(scause);
        // printString2("\tstval:"); printInteger2(r_stval());
        // printString2("\tsepc:"); printInteger2(r_sepc());
        // printString2("\tsstatus:"); printInteger2(r_sstatus());
        // printString2(".\n");
        printString("Greska: ");
        printInt(scause);
        printString("! \n");
    }
}