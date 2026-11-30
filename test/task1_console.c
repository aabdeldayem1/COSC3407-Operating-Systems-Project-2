//
// Created by Ahmed Abdel-Dayem on 2026-11-30.
//

#include "syscall.h"
#include <stdio.h>
#include <stdlib.h>
#include <c++/v1/cstring>

int main() {
    char msg[] = "Test 2: Type 5 characters: ";
    char buf[5];
    int n;

    write(1, (void*) msg, 27);
    n = read(0, buf, 5);
    write(1, (void*) "\nEcho: ", 7);
    if (n > 0) {
        write(1, (void*) buf, n);
    }
    write(1, (void*) "\nPASS Test 2\n", 9);
    exit(0);
}
