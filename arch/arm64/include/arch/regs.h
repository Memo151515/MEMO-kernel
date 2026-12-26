#pragma once
#include <stdint.h>

/* Exception frame reserved for the future EL1 vector table. */
struct regs {
    uint64_t x[31];
    uint64_t sp, pc, pstate;
    uint64_t int_no, err_code;
};
#define REGS_IP(r) ((r)->pc)
#define REGS_CS(r) ((r)->pstate)
#define SYSCALL_NR(r) ((r)->x[8])
#define SYSCALL_A1(r) ((r)->x[0])
#define SYSCALL_A2(r) ((r)->x[1])
#define SYSCALL_A3(r) ((r)->x[2])
#define SYSCALL_RET(r) ((r)->x[0])
