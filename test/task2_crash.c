//
// Created by Ahmed Abdel-Dayem on 2026-12-03.
//

#include "syscall.h"

int main () {
    int *bad = (int *) 0x7FFFFF0;
    *bad = 42; //illegal mem access -> kernel should terminate this
    exit(0);
}