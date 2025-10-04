#include "modif_mat.hpp"
#include "printing.hpp"
#include "../h/tcb.hpp"
#include "../h/syscall_c.h"

static int next = 17;
constexpr long mulpl = 53*61*7*113;
constexpr int modl = 17*13*11*31;
constexpr long incr = 5654465;

static void srand(int seed) {
    next = seed;
}

static int rand() {
    next = (mulpl * next + incr) % modl;
    return next;
}

static int histogram[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

struct Args {
    int idex;
    int len;
    int* own_column;
    int* own_histogram;
};

void workerBody(void* args) {
    auto my_args = (Args*) args;
    int my_idex = my_args->idex;
    int my_len = my_args->len;
    int* my_own_column = my_args->own_column;
    int* my_own_histogram = my_args->own_histogram;
    printString("\nWorker ");
    printInt(my_idex);
    printString(" start\n");
    for (int i = 0; i < my_len; i++) {
//        printString("Column: ");
//        printInt(my_own_column[0]);
//        printString("\n");
//        printString("Histo: ");
//        printInt(my_own_histogram[0]);
//        printString("\n");
        my_own_histogram[my_own_column[i] % 10]++;
        if (i % 10 == 0) thread_dispatch();
    }
//    printString("\nWorker ");
//    printInt(my_idex);
//    printString(" end\n");
}




void modif_mat() {
    char inputM[30];
    char inputN[30];
    int m, n;

    printString("Unesite broj redova?\n");
    getString(inputM, 30);
    m = stringToInt(inputM);
    printString("Unesite broj kolona?\n");
    getString(inputN, 30);
    n = stringToInt(inputN);

    srand(17);

    int** mat = (int**) mem_alloc(m * sizeof(int*));
    if(!mat) {
        printString("No memory\n");
        return;
    }
    for (int i = 0; i < m; i++) {
        mat[i] = (int*) mem_alloc(n * sizeof(int));
        if(!mat[i]) {
            printString("No memory\n");
            return;
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            mat[i][j] = rand();
        }
    }

    printString("\nPRAZAN HISTORGAM:\n");
    for (int i = 0; i < 10; i++) {
        printInt(histogram[i]);
        printString("\t");
    }
    printString("\n");

    printString("\nMATRICA:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printInt(mat[i][j]);
            printString("\t");
        }
        printString("\n");
    }
    printString("\n");

    thread_t* thrs = (thread_t*) mem_alloc(m * sizeof(thread_t));
    if(!thrs) {
        printString("No memory\n");
        return;
    }
    Args* args = (Args*) mem_alloc(m * sizeof(Args));
    if(!args) {
        printString("No memory\n");
        return;
    }
    int ** histograms = (int**) mem_alloc(m * sizeof(int*));
    if(!histograms) {
        printString("No memory\n");
        return;
    }
    for (int i = 0; i < m; i++) {
        histograms[i] = (int*) mem_alloc(10 * sizeof(int));
        if(!histograms[i]) {
            printString("No memory\n");
            return;
        }
        for (int j = 0; j < 10; j++) {
            histograms[i][j] = 0;
        }
    }

    for (int i = 0; i < m; i++) {
        args[i].len = n;
        args[i].idex = i;
        args[i].own_column = mat[i];
        args[i].own_histogram = histograms[i];
        thread_create(&thrs[i], workerBody, &args[i]);
    }

    while (true) {
        for (int i = 0; i < m; i++) {
            if (!thrs[i]->isFinished()) goto dsptch;
        }
        break;
        dsptch:
            thread_dispatch();
    }

    // Gather computed values:
    for (int i = 0; i < m; i++) {
        for(int j = 0; j < 10; j++) {
            histogram[j]+=histograms[i][j];
        }
    }
    printString("\nHISTORGAM:\n");
    for (int i = 0; i < 10; i++) {
        printInt(histogram[i]);
        printString("\t");
    }
    printString("\n");

    rand();
}