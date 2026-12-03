//
// Created by Ahmed Abdel-Dayem on 2026-12-03.
//Tests 3b, 4, 5, 6, 7

#include "stdio.h"
#include "stdlib.h"
#include "syscall.h"

char pageBufOut[2048];
char pageBufIn[2048];

int main() {
    int pids[32];
    int pid1, pid2, status1, status2, res, i, fd, n, count;
    int offset;
    char *crossOut;
    char *crossIn;
    char *args1[2];
    char *args2[2];

    printf("Task 2: TESTS PART 2\n");

    //test 3b
    printf("---Test 3b: memory exhaustion (exec)---\n");
    count = 0;
    while (count < 32) {
        pid1 = exec("matmult.coff", 0, 0);
        if (pid1 == -1) break;
        pids[count] = pid1;
        count++;
    }
    if (count == 32) {
        printf("FAIL Test 3b: expected exec to hit memory limit beofre 32");
        exit(1);
    }

    //clean frames
    for (i = 0; i < 32; i++) {
        join(pids[i], &status1);
    }

    pid1 = exec("task2_noop.coff", 0, 0);
    if (pid1 <= 0 || join(pid1, &status1) != 1) {
        printf("FAIL Test 3b: memory not returned\n");
        exit(1);
    }

    printf("PASS Test 3b: Exhausted cleanly after %d procs and recovered\n", count);

    //test 4
    printf("---Test 4: memory isolation---");
    args1[0] = "task2_iso_worker.coff";
    args1[1] = "1";
    args2[0] = "task2_iso_worker.coff";
    args2[1] = "2";

    pid1 = exec("task2_iso_worker.coff", 2, args1);
    pid2 = exec("task2_iso_worker.coff", 2, args2);

    if (pid1 <= 0 || pid2 <= 0) {
        printf("FAIL Test 4: failed exec\n");
        exit(1);
    }
    if (join(pid1, &status1) != 1 || status1 != 0) {
        printf("FAIL Test 4: worker 1 failed (status = %d)\n",status1);
        exit(1);
    }
    if (join(pid2, &status2) != 1 || status2 != 0) {
        printf("FAIL Test 4: worker 2 failed (status = %d)\n",status2);
        exit(1);
    }

    printf("PASS Test 4: memory isolated\n\n");

    //test5
    printf("---Test 5: Page boundry transder (read&write)---\n");
    offset = 1024 - ((int)pageBufOut % 1024)  - 50;
    if (offset < 0) offset += 1024;
    crossOut = pageBufOut + offset;

    offset = 1024 - ((int)pageBufIn % 1024) - 50;
    if (offset < 0) offset += 1024;
    crossIn = pageBufIn + offset;

    for (i = 0; i < 100; i++) {
        crossOut[i] = (char)('A' + (i%26));
    }

    fd = creat("task2_boundary.txt");
    if (fd < 2) {
        printf("FAIL Test 5: could not create file\n");exit(1);
        exit(1);
    }
    if (write(fd, (void*) crossOut, 100) != 100) {
        printf("FAIL Test 5: cross page write failed\n");exit(1);
    }
    close(fd);

    fd = open("task2_boundary.txt");
    if (fd < 2) {
        printf("FAIL Test 5: could not open file\n");exit(1);
    }
    n = read(fd, (void*)crossIn, 100);
    if (n != 100) {
        printf("FAIL Test 5: cross page read resturned %d\n", n);
        exit(1);
    }
    for (i = 0; i < 100; i++) {
        if (crossIn[i] != crossOut[i]) {
            printf("FAIL Test 5: cross page read failed--- MISMATCH AT BYTE %d\n", i);
            exit(1);
        }
    }
    close(fd);
    printf("PASS Test 5: 100 byte cross page read/write\n");

    //test 6
}