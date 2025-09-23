#ifndef _MEMORY_ALLOCATOR_HPP_
#define _MEMORY_ALLOCATOR_HPP_

#include "../lib/hw.h"

struct FreeMem {
    FreeMem* next;
    FreeMem* prev;
    size_t size;
};

struct TakenMem {
    TakenMem* next;
    TakenMem* prev;
    size_t size;
};

class MemoryAllocator{
    static FreeMem* freeHead;
    static TakenMem* takenHead;
    static MemoryAllocator* instance;
    static int tryToJoin(FreeMem*);
    static bool initialized;

public:
    static void init();
    static MemoryAllocator* getInstance();
    static void* mem_alloc(size_t);
    static int mem_free(void*);
    static uint64 get_free_space();
    static uint64 get_largest_free_block();
};

#endif //_MEMORY_ALLOCATOR_HPP_
