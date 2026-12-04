//
// Created by Ahmed Abdel-Dayem on 2026-11-30.
//

#include "syscall.h"
#include "stdio.h"

int main() {
    int pid, status, res;

    printf("Test 7: Child halt restricted\n");
    pid = exec("task1_halt_child.coff", 0, 0);
    if (pid <= 0) {
        printf("FAIL Test 7: exec failed\n");
    }

    res = join(pid, &status);
    if (res != 1 || status != 42) {
        printf("FAIL Test 7: join=%d status%d \n", res, status);
        exit(1);
    }

    printf("PASS Test 7: machined stayed up and child exited with %d\n", status);
    exit(0);
}