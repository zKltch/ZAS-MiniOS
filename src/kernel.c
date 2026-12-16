#include "console.h"
#include "fs.h"
#include "idt.h"
#include "kalloc.h"
#include "kpanic.h"
#include "nvme.h"
#include "pic.h"
#include "pit.h"
#include "puts.h"
#include "schedule.h"
#include "task_handler.h"
#include "vmm.h"
#include <stdint.h>

extern char rodata_end[];
extern char text_start[];
extern char bss_end[];

// void isr_handler(void) {
//   puts("ISR Handler Called!\n");
//   return;
// }

void kmain(void *multiboot_info) {

  kmem_init((char *)p2v(PHYTOP), (char *)p2v(PHYEND));
  kvminit();
  init_idt();
  PIC_remap(PIC1_OFFSET, PIC2_OFFSET);

  IRQ_clear_mask(0);
  pit_init(100);

  PCI_DEVICE device = {0};
  PciScanNvme(&device);
  NvmeInit(device.BAR0);
  // NvmeIdentifyTest();
  NvmeInitIoQueues();
  // NvmeReadWriteTest();

  fs_mount();

  sti();
  // __asm__ volatile("xor %%ecx, %%ecx\n\t"   
  //                  "div %%ecx"              
  //                  ::: "eax", "ecx", "edx");

  // __asm__ volatile("int $0x80" ::"a"(5) : "memory");

  // *(volatile uint64_t *)0xdeadbeef000 = 1;

  // fs_test();

  // puts("meow\n");
  // puts_hex(BASE((uint64_t)text_start));
  // puts("\n");
  // puts_hex(((uint64_t)rodata_end));
  // puts("\n");
  // puts_hex(BASE((uint64_t)bss_end));
  //__asm__ volatile("int $0");

  // struct task *task_handler = InitTask((void *)handler, 0x1000);
  struct task *task_test = InitTask((void *)console_handler, 0x1000);
  schedule();
  hlt();
}
