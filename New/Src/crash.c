/* crash.c - crashes on request, for testing fault.c */
#include <stdint.h>
#include "crash.h"

#define BAD_ADDRESS  0x30000000UL       /* no memory here */

/* The PC writes 1-4 here through the ST-LINK */
static volatile uint32_t crash_request = 0U;

static void crash_bad_read(void)
{
    volatile uint32_t value = *(volatile uint32_t *)BAD_ADDRESS;
    (void)value;
}

static void crash_undefined(void)
{
    __asm volatile ("udf #0");          /* an instruction that doesn't exist */
}

static void crash_divide(void)
{
    volatile int32_t zero   = 0;
    volatile int32_t result = 100 / zero;
    (void)result;
}

static void crash_bad_call(void)
{
    void (*volatile function)(void) = (void (*)(void))0x08000000UL;   /* even: no Thumb bit */
    function();
}

void crash_poll(void)
{
    if (crash_request == 1U) {
        crash_bad_read();
    } else if (crash_request == 2U) {
        crash_undefined();
    } else if (crash_request == 3U) {
        crash_divide();
    } else if (crash_request == 4U) {
        crash_bad_call();
    }
}
