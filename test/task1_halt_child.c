//
// Created by Ahmed Abdel-Dayem on 2026-11-30.
//

#include "stdio.h"
#include "syscall.h"

int main() {
    printf("Chile calling halt() ... \n");
    halt();
    printf("child came out of halt\n");
    exit(42);
}