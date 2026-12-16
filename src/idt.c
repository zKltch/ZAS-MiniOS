#include "idt.h"
#include "pic.h"
#include "puts.h"


struct idt_entry_struct idt_entries[256];
struct idt_ptr_struct idt_ptr;

// extern void isr_stub(); useless
extern void syscall_stub();
extern void keyboard_stub();
extern void PitTimer_stub();
extern void spurious_stub();
extern uint64_t isr_table[32];

static void idt_set_gate(uint8_t num, uint64_t base, uint16_t sel,
                         uint8_t flags) {
  idt_entries[num].offset_low = base & 0xFFFF;
  idt_entries[num].selector = sel;
  idt_entries[num].ist = 0;
  idt_entries[num].type_attr = flags;
  idt_entries[num].offset_mid = (base >> 16) & 0xFFFF;
  idt_entries[num].offset_high = (base >> 32) & 0xFFFFFFFF;
  idt_entries[num].zero = 0;
}

void init_idt(void) {
  memset(idt_entries, 0, sizeof(idt_entries));
  // __asm__ volatile("xor %%rax, %%rax\n\t"
  //                  "mov $0, %%rcx\n\t"
  //                  "lea %0, %%rdi\n\t"
  //                  "mov $4096, %%rdx\n\t"
  //                  "rep stosb\n\t"
  //                  :
  //                  : "m"(idt_entries)
  //                  : "rax", "rcx", "rdi", "rdx", "memory");

  idt_ptr.limit = (uint16_t)(sizeof(idt_entries) - 1);
  idt_ptr.base = (uint64_t)&idt_entries;

  // flags 0x8E for ring 0 interrupt gate, 0x8F for ring 0 trap gate, 0xEE for
  // ring 3 interrupt gate
  for (int i=0; i<32; i++) {
    idt_set_gate(i, isr_table[i], 0x08, 0x8E);
  }
  idt_set_gate(0x21, (uint64_t)keyboard_stub, 0x08, 0x8E);
  idt_set_gate(0x20, (uint64_t)PitTimer_stub, 0x08, 0x8E);
  idt_set_gate(0x27, (uint64_t)spurious_stub, 0x08, 0x8E);
  idt_set_gate(0x80, (uint64_t)syscall_stub, 0x08, 0xEE);

  __asm__ volatile("lidt %0" : : "m"(idt_ptr));
}
