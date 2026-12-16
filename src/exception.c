#include "trap.h"
#include "kpanic.h"
#include "puts.h"

void exception_handler(trapframe *r) {
    clear();
    puts("Exception! vector=");
    puts_hex(r->vector);
    puts_hex(r->error_code);
    while(1)
        hlt();
}