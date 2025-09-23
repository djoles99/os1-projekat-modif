#include "../lib/console.h"
#include "../h/MemoryAllocator.hpp"

TakenMem* MemoryAllocator::takenHead = nullptr;
FreeMem* MemoryAllocator::freeHead = nullptr;
bool MemoryAllocator::initialized = false;
MemoryAllocator* MemoryAllocator::instance = nullptr;

void MemoryAllocator::init() {
    if (!initialized) {
        initialized=true;
        freeHead = (FreeMem*) HEAP_START_ADDR;
        freeHead->size = (size_t) HEAP_END_ADDR - (size_t) HEAP_START_ADDR;
        freeHead->next = freeHead->prev = nullptr;
        getInstance();
    }
}

MemoryAllocator* MemoryAllocator::getInstance() {
    if (!initialized) { init(); }
//    if (instance == nullptr) {
//        // instance = (MemoryAllocator*)MemoryAllocator::mem_alloc(sizeof(MemoryAllocator));
//        // init();
//    }
    return instance;
}

void* MemoryAllocator::mem_alloc(size_t sz) {
    if (sz<=0) return nullptr;
    if (!initialized) init();
    sz=(sz+MEM_BLOCK_SIZE-1+sizeof(TakenMem))/MEM_BLOCK_SIZE;
    sz*=MEM_BLOCK_SIZE;
    for (FreeMem* cur=freeHead; cur; cur=cur->next) {
        if (cur->size<sz) continue;
        if (cur->size - sz < sizeof(FreeMem)) {//ako nema mesta za FM elem, ceo prostor se dodeljuje a FM brise iz liste
            cur->prev ? cur->prev->next = cur->next : freeHead = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
        }
        else {//ako ima mesta pravi se novi na kraju cur+sz velicine size-sz a na mesto cur ce biti takenMem
            auto newFM = (FreeMem*)((char*)cur+sz);
            newFM->prev = cur->prev;
            newFM->next = cur->next;
            newFM->size = cur->size - sz;
            cur->prev ? cur->prev->next = newFM : freeHead = newFM;
            if (cur->next) cur->next->prev = newFM;
        }

        TakenMem* t = nullptr;
        if(takenHead && (char*)cur > (char*)takenHead)
            for(t=takenHead; t->next && (char*)cur > (char*) t->next; t=t->next);
        auto newSeg = (TakenMem*) cur;
        newSeg->prev = t;
        newSeg->size = sz;
        newSeg->next = t ? t->next : takenHead;
        if(newSeg->next) newSeg->next->prev = newSeg;
        t ? t->next = newSeg : takenHead = newSeg;

        return (char*)cur + sizeof(TakenMem);
    }

    return nullptr;
}

int MemoryAllocator::mem_free(void *addr) {
    if (!addr) return -1;
    if (!initialized) return -4;
    TakenMem* t;
    auto tm = (TakenMem*)((char*)addr - sizeof(TakenMem));
    for (t = takenHead; t && t<=tm; t = t->next) {
        if (t==tm){
            goto delete_from_takens;
        }
    }
    return -2;

    delete_from_takens:
    t->prev ? t->prev->next = t->next : takenHead = t->next;
    if (t->next) t->next->prev = t->prev;

    FreeMem* cur;
    if (!freeHead || addr<(char*)freeHead) {
        cur=nullptr;
    }
    else{
        for(cur=freeHead; cur->next!=nullptr && addr>(char*)(cur->next); cur=cur->next);
    }
    auto newSeg = (FreeMem*)tm;//(FreeMem*)((char*)addr - sizeof(TakenMem));
    // newSeg->size = 0;
    newSeg->prev = cur;
    if (cur) newSeg->next=cur->next;
    else newSeg->next=freeHead;
    if (newSeg->next) newSeg->next->prev = newSeg;
    if (cur) cur->next = newSeg;
    else freeHead=newSeg;
    tryToJoin(newSeg);
    tryToJoin(cur);
    return 0;
}

int MemoryAllocator::tryToJoin(FreeMem *cur) { //Pokusaj spajanja FMseg sa sledecim (u listi) seg
    if (!cur) return 0;
    if (cur->next && ((char*)cur+cur->size) == (char*)(cur->next)){
        //Moze da se spoji
        cur->size += cur->next->size;
        cur->next = cur->next->next;
        if (cur->next) cur->next->prev = cur; //povratno povezivanje unazad ako je postojao seg nakon zamenjenog seg
        return 1;
    }
    return 0;
}

uint64 MemoryAllocator::get_free_space() {
    uint64 fspc = 0;
    if (!initialized) { init(); }
    for (auto curr = freeHead; curr != nullptr; curr = curr->next) {
        fspc += curr->size;
    }
    return fspc;
}
uint64 MemoryAllocator::get_largest_free_block() {
    uint64 larg_blk = 0;
    if (!initialized) { init(); }
    for (auto curr = freeHead; curr != nullptr; curr = curr->next) {
        if (curr->size > larg_blk) larg_blk = curr->size;
    }
    return larg_blk;
}