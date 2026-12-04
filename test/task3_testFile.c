//
// Created by Ahmed Abdel-Dayem on 2026-12-04.
//

#include "stdio.h"
#include "stdlib.h"
#include "syscall.h"

static void intToStr(int n, char *buf) {
    char tmp[16];
    int i = 0;
    int j = 0;

    if (n == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }
    while (i > 0) {
        tmp[i++] = (char)('0' + (n % 10));
        n = n / 10;
    }

    while (i > 0) {
        buf[j++] = tmp[i--];
    }
    buf[j] = '\0';
}

int main () {
    int p1, p2, p3;
    int status;
    int ret, ret2;
    int i, k;
    volatile int spin;
    char *args3[3];
    char *badArgs[2];
    char *modeArg[1];
    char *sibArgs[2];
    char pidStr[16];
    int fd1, fd2, fd3;

    printf("-----Task 3: Exec, Join, Exit test -------\n\n");

    //EXEC TESTS
    printf("\tTest 1: Unique process IDs\n");
    p1 = exec("task3_child.coff", 0, 0);
    p2 = exec("task3_child.coff", 0, 0);
    p3 = exec("task3_child.coff", 0, 0);
    printf(" PIDs: %d, %d, %d\n", p1, p2, p3);
    if (p1 < 0 || p2 < 0 || p3 < 0 || p1 == p2 || p1 == p3 || p2 == p3) {
        printf("\t\tFAIL exec test 1: PIDs not distinct/non neg \n");
        exit(1);
    }
    join(p1, &status);
    join(p2, &status);
    join(p3, &status);
    printf("\t\tPASS ecev Test 1 \n\n");

    //test 2
    printf("\tTest 2: Argument passing\n");
    args3[0] - "ABC";
    args3[1] - "12";
    args3[2] - "T";
    p1 = exec("task3_child.coff", 3, args3);
    if (p1 < 0 || join(p1, &status) != 1 || status != 0) {
        printf("\t\tFAIL exec test 2\n");
        exit(1);
    }

    printf("\tTest 2: PASS\n");

    //test3
    printf("\texec Test 3: Bad File\n");
    p1 = exec("does_not_exist.coff", 0, 0);
    p2 = exec("testFile.c", 0, 0);
    p3 = exec((char *)0x7FFFFFF0, 0, 0);
    if (p1 != -1 || p2 != -1 || p3 != -1) {
        printf("\t\tFAIL exec Test 3: got %d, %d, %d\n", p1, p2, p3);
        exit(1);
    }
    printf("\tPASS exec Test 3\n\n");

    //test 4
    printf("\texec Test 4: Bad Arguments\n");
    p1 = exec("task3_child.coff", -1, args3);
    p2 = exec("task3_child.coff", 1, (char **)0x7FFFFFF0);
    badArgs[0] = "valid";
    badArgs[1] = (char *)0x7FFFFFF0;
    p3 = exec("task3_child.coff", 2, badArgs);
    if (p1 != -1 || p2 != -1 || p3 != -1) {
        printf("\t\tFAIL exec Test 4: got %d, %d, %d\n", p1, p2, p3);
        exit(1);
    }
    printf("\tPASS exec Test 4\n\n");

    //JOIN TESTS

    //test 1;

    printf("\tjoin test 1: basic wait\n");
    modeArg[0] = "wait";
    p1 = exec("task3_child.coff", 1, modeArg);
    if (p1 < 0 || join(p1, &status) != 1) {
        printf("\t\tFAIL join test 1\n");
        exit(1);
    }
    printf("    parent done \n");
    printf("\tPASS join test 1");

    //test2
    modeArg[0] = "status";
    p1 = exec("task3_child.coff", 1, modeArg);
    status = -1;
    ret = join(p1, &status);
    printf("\tjoin returned %d, status = %d\n", ret, status);
    if (ret != 1 || status != 42) {
        printf("\t\tFAIL join test 2\n");
        exit(1);
    }
    printf("\tPASS join test 2");

    //test3
    printf("\tJOIN Test 3: non child join\n");
    modeArg[0] = "wait";
    p1 = exec("task3_child.coff", 1, modeArg);
    intToStr(p1, pidStr);
    sibArgs[0] = "sibling";
    sibArgs[1] = pidStr;
    p2 = exec("task3_child.coff", 2, sibArgs);
    ret = join(p2, &status);
    join(p1, &ret2);

    if (ret != 1 || status != 0) {
        printf("\t\tFAIL join test 3\n");
        exit(1);
    }
    printf("\tPASS join test 3\n");

    //test4

    printf("Join test 4: Finish before join & double join\n");
    modeArg[0] = "fast";
    p1 = exec("task3_child.coff", 1, modeArg);
    //busy waiting so child exits before child
    spin = 0;
    for (k = 0; k < 50000; k++) {
        spin++;
    }
    status = -1;
    ret = join(p1, &status);
    ret2 = join(p1, &status);

    if (ret != 1 || status != 77 || ret2 != -1) {
        printf("\t\tFAIL join test 4: first: %d (st = %d), second: %d\n", ret, status, ret2);
        exit(1);
    }
    printf("\tPASS join test 4\n");

    //EXIT TESTS

    //test1

    printf("exit Test 1: Open files closed files\n");
    modeArg[0] = "files";
    p1 = exec("task3_child.coff", 1, modeArg);
    if (p1 < 0 || join(p1, &status) != 1 || status != 0) {
        printf("\t\tFAIL exec Test 1: child failed\n");
        exit(1);
    }
    if (unlink("t3_f1.txt") != 0 || unlink("t3_f2.txt") != 0 || unlink("t3_f3.txt") != 0) {
        printf("\t\tFAIL exit test 1: unlink failed\n");
        exit(1);
    }

    fd1 = creat("t3_f1.txt");
    fd2 = creat("t3_f2.txt");
    fd3 = creat("t3_f3.txt");
    if (fd1 < 0 || fd2 < 0 || fd3 < 0) {
        printf("\t\tFAIL exit test 1: reopen failed\n");
        exit(1);
    }
    
    close(fd1);
    close(fd2);
    close(fd3);
    unlink("t3_f1.txt");
    unlink("t3_f2.txt");
    unlink("t3_f3.txt");
    printf("\tPASS Exit test 1\n");

    //test 2
    printf("exit Test 2: memory released (20 iterations)\n");
    for (i = 0; i < 20; i ++) {
        p1 = exec("task3_child.coff", 0, 0);
        if (p1 < 0 || join(p1, &status) != 1) {
            printf("\t\tFAIL exec Test 2: at interation %d\n", i);
            exit(1);
        }
    }
    printf("\tPASS Exit test 2\n");

    //test3
    printf("exit Test 3: abnormal termination\n");
    modeArg[0] = "crash";
    p1 = exec("task3_child.coff", 1, modeArg);
    ret = join(p1, &status);
    if (ret != 0) {
        printf("\t\tFAIL exec Test 3: expected join to return 0, got %d\n", ret);
        exit(1);
    }
    printf("\tPASS Exit test 3\n");

    printf("PASSED ALL TASK 3 TESTS");
    exit(0);
    return 0;
}