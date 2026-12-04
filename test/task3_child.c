//
// Created by Ahmed Abdel-Dayem on 2026-12-04.
//

#include "stdio.h"
#include "stdlib.h"
#include "syscall.h"

int main (int argc, char *argv[]) {
    int i;
    int st;
    int sibPid;
    int r1, r2;
    int fd1, fd2, fd3;
    int *badPtr;

    if (argc == 0) {
        exit(0);
    }

    //join test 1 basic wait
    if (argc == 1 && strcmp(argv[0], "wait") == 0) {
        printf("[child] line 1\n");
        printf("[child] line 2\n");
        printf("[child] line 3\n");
        printf("[child] done\n");
        exit(0);
    }

    //join test 2 exit status
    if (argc == 1 && strcmp(argv[0], "status") == 0) {
        exit(42);
    }

    //join test 4 finished before join
    if (argc == 1 && strcmp(argv[0], "fast") == 0) {
        exit(77);
    }

    //exit test 1: open files closed

    if (argc == 1 && strcmp(argv[0], "files") == 0) {
        fd1 = creat("t3_f1.txt");
        fd2 = creat("t3_f2.txt");
        fd3 = creat("t3_f3.txt");
        if (fd1 < 0 || fd2 < 0 || fd3 < 0) {
            exit(1);
        }

        exit(0); //intentional exit before closing files
    }

    //exit test 3
    if (argc == 1 && strcmp(argv[0], "crash") == 0) {
        badPtr = (int*)0x7FFFFFF0;
        *badPtr = 999;
        exit(0);
    }

    //join test 3;
    if (argc == 2 && strcmp(argv[0], "sibling") == 0) {
        sibPid = atoi(argv[1]);
        r1 = join(sibPid, &st);
        r2 = join(999, &st);
        if (r1 == -1 && r2 == -1) {
            exit(0);
        }
        exit(1);
    }

    //exec test 2
    printf("[child] argc = %d\n", argc);
    for (i = 0; i < argc; i++) {
        printf("[child] argv[%d] = \"%s\"\n", i, argv[i]);
    }
    exit(0);
    return 0;
}