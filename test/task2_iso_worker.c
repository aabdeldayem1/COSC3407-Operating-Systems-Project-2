//
// Created by Ahmed Abdel-Dayem on 2026-12-03.
//

#include "syscall.h"
#include "stdio.h"
#include "stdlib.h"

#define ARR_SIZE 512
int sharedArr[ARR_SIZE];

int main(int argc, char *argv[]) {
    int val, i, j;

    val = (argc > 1 ? atoi(argv[1]) : 1);

    for (i = 0; i < ARR_SIZE; i++) {
        sharedArr[i] = val;
    }

    //busy waiting so timer interrupts deals with both processes.
    for (j = 0; j < 2000; j++) {
        for (i = 0; i < 50; i++) {}
    }
}