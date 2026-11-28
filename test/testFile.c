//
// Created by Ahmed Abdel-Dayem on 2026-11-28.
//

#include "stdio.h"
#include "stdlib.h"
#include "syscall.h"

int main() {
    int fd, fd2, n, i, freeFd, reusedFd;
    int fds[16];
    char buf[16];

    printf("--------Task 1: File Syscall and Global File Table Tests -------- \n\n");
    printf("\t Test 1: Basic Round Trip");

    fd = creat("a.txt");
    if (fd < 2) {printf("FAIL Test 1: creat returned %d\n", fd); exit(1);}
    if (write(fd, (void *) "hello", 5) != 5) {printf("FAIL Test 1: write returned %d\n", fd); exit(1);}
    if (close(fd) != 0) {printf("FAIL Test 1: close returned %d\n", fd); exit(1);}

    fd2 = open("a.txt");
    if (fd2 < 2) {printf("FAIL Test 1: open returned %d\n", fd); exit(1);}
    n = read(fd2, buf, 5);
    if (n != 5) {printf("FAIL Test 1: read returned %d\n", fd); exit(1);}
    write(1, buf, 5);
    write(1, (void*) "\n", 1);
    close(fd2);
    printf("\tTest 1: PASSES\n\n");

    printf("\tTest 2: DONE IN ANOTHER C PROGRAM \n\n");

    printf("\tTest 3: Invalid Descriptor\n");
    if (read(-1, buf, 5) != -1) {printf("FAIL Test 3: read(-1) returned %d\n", fd); exit(1);}
    if (write(-1, (void*) "hi", 2) != -1) {printf("FAIL Test 3: write(-1) returned %d\n", fd); exit(1);}
    if (close(-1) != -1) {printf("FAIL Test 3: close(-1) returned %d\n", fd); exit(1);}

    if (read(99, buf, 5) != -1) {printf("FAIL Test 3: read(99) returned %d\n", fd); exit(1);}
    if (write(99, (void*) "hi", 3) != -1) {printf("FAIL Test 3: write(99) returned %d\n", fd); exit(1);}
    if (close(99) != -1) {printf("FAIL Test 3: close(99) returned %d\n", fd); exit(1);}

    if (read(fd2, buf, 5) != -1) {printf("FAIL Test 3: read(fd2) returned %d\n", fd); exit(1);}
    if (write(fd2, (void*) "hi", 2) != -1) {printf("FAIL Test 3: write(fd2) returned %d\n", fd); exit(1);}
    if (close(fd2) != -1) {printf("FAIL Test 3: close(fd2) returned %d\n", fd); exit(1);}
    printf("\tTest 3: PASSED \n\n");

    printf("\tTest 4: Bad Arguments\n");
    if (open("does_not_exist_file.txt") != -1) {printf("FAIL Test 4: open a nonexistant file\n"); exit(1);}
    if (open((char*)0x7FFFFFF0) != -1) {printf("FAIL Test 4: open a bad ptr\n"); exit(1);}
    fd = open("a.txt");
    if (fd < 2) {printf("FAIL Test 4: open returned %d\n", fd); exit(1);}
    if (read(fd, (char*)0x7FFFFFF0, 5) != -1) {printf("FAIL Test 4: read bad ptr\n"); exit(1);}
    if (write(fd, (char*) 0x7FFFFFF0, 5) != -1) {printf("FAIL Test 4: write bad ptr\n"); exit(1);}
    if (read(fd,buf, -5) != -1) {printf("FAIL Test 4: read neg len\n"); exit(1);}
    close(fd);
    printf("\tTest 4: PASSED \n\n");

    printf("\tTest 5: Descriptor Reuse and Limit)\n");
    i = 0;
    while (i < 16) {
        fd = open("a.txt");
        if (fd == -1) break;
        fds[i] = fd;
        i++;
    }
    if (i != 14) {printf("FAIL Test 5: expected 14 open files but got %d\n", i); exit(1);}

    if (creat("t5_no_create.txt") != -1) {
        printf("FAIL Test 5: creat succeeded even though FC table if full\n");
        exit(1);
    }

    freeFd = fds[5];
    if (close(freeFd) != 0) {
        printf("FAIL Test 5: close returned %d\n", freeFd); exit(1);
    }
    reusedFd = open("a.txt");
    if (reusedFd != freeFd) {
        printf("FAIL Test 5: expected reused fd %d, got %d\n", freeFd, reusedFd); exit(1);
    }
    fds[5] = reusedFd;

    for (n= 0;n < i; n++) {
        close(fds[n]);
    }

    if (open("t5_no_create.txt") != -1) {
        printf("FAIL Test 5: create modified disk when FD table was full\n");
        exit(1);
    }

    printf("\tTest 5: PASSED \n\n");

    printf("\tTest 6: Unlink\n");
    fd =creat("t6_temp.txt");
    if (fd < 2) {printf("FAIL Test 6: unlink returned %d\n", fd); exit(1);}
    close(fd);
    if (unlink("t6_temp.txt") != 0) {printf("FAIL Test 6: 1st unlink failed %d\n", fd); exit(1);}
    if (open("t6_temp.txt") != -1) {
        printf("FAIL Test 6: opened after unlink succeeeded \n");
        exit(1);
    }
    if (unlink("t6_temp.txt") != -1) {printf("FAIL Test 6: 2nd unlink succeeded\n"); exit(1);}

    //global file table
    fd = creat("t6_gft.txt");
    if (fd < 2) {printf("FAIL Test 6: create failed \n"); exit(1);}
    if (write(fd, (void*)"abc", 3) != 3) {printf("FAIL Test 6: write failed \n"); exit(1);}
    close(fd);

    fd = open("t6_gft.txt");
    if (fd < 2) {printf("FAIL Test 6: open failed \n"); exit(1);}
    if (unlink("t6_gft.txt") != 0) {printf("FAIL Test 6: unlink failed\n"); exit(1);}
    if (open("t6_gft.txt") != -1) {printf("FAIL Test 6: reopened pending unlink file \n"); exit(1);}
    if (read(fd, buf, 3) != 3) {printf("FAIL Test 6: could not read open unlinked file \n"); exit(1);}
    close(fd);
    if (open("t6_gft.txt") != -1) {printf("FAIL Test 6: file sitll exists after last close \n"); exit(1);}

    unlink("a.txt");
    printf("\tTest 6: PASSED \n\n");

    printf("\tTest 7: DONE IN ANOTHER C PROGRAM \n\n");

    printf("------Tests 1, 3, 4, 5, 6 PASSES! ------\n");
    exit(0);
    return 0;
}


