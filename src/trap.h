#ifndef TRAP_H
#define TRAP_H

#include <stdint.h>

typedef struct {
  uint64_t r15, r14, r13, r12, rbp, rbx;              // callee-saved
  uint64_t r11, r10, r9, r8, rdi, rsi, rdx, rcx, rax; // caller-saved
  uint64_t rip, cs, rflags, rsp, ss;
} regs;

typedef struct { // new one, should delete orriginal one regs while all task done
  uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
  uint64_t rbp, rdi, rsi, rdx, rcx, rbx, rax;
  uint64_t vector, error_code;
  uint64_t rip, cs, rflags, rsp, ss;
} trapframe;

#endif

