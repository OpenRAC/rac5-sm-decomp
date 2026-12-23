/* RAC5 role
 * Symbol: GetTimerSystemTime
 * Name: GetTimerSystemTime
 * Kind: recovered
 * Subsystem: Kernel library / Timers
 * Confidence: high
 * Behavior: Returns the system time from the counter of timer 2 and the
 *   number of its overflows, in units that do not depend on the clock setting.
 *   Interrupts are disabled during the read.
 * Evidence: The boot symbol table names this address. InitTimer clears the
 *   count of overflows in D_01EFFF90 and starts timer 2, and
 *   iGetTimerSystemTime is the form for interrupt handlers.
 * Scope: SCUS_976.15, BOOT 0x01ED9A30, one placement
 */

/* USA boot 0x01ED9A30, 124 bytes. */
typedef struct {
    unsigned long overflows;
    int interrupt_id;
    int serial;
    int used;
    struct TimerCounter *free_list;
    struct TimerCounter *head;
    int active;
} TimerState;

extern TimerState D_01EFFF90;
extern int DIntr(void);
extern int EIntr(void);

unsigned long GetTimerSystemTime(void)
{
    int interrupts_enabled = DIntr();
    unsigned long time;

    /* FAKEMATCH: assembly block that reads the counter of timer 2 and adds the number of its overflows, one more when
     * an overflow is pending, then scales the sum by the clock divider. Retail does it in $t0 to $t2 without the
     * scheduling of the compiler; iGetTimerSystemTime holds the same instructions. OpenRAC/rac3-decomp has the
     * block in func_0012DCB0. */
    __asm__ __volatile__(
        ".set noreorder\n"
        "lwu %0, 0(%1)\n"
        "lw $8, 16(%1)\n"
        "ld $10, %2\n"
        "andi $9, $8, 0x800\n"
        "beqz $9, .+16\n"
        "li $9, 2\n"
        "lwu %0, 0(%1)\n"
        "daddiu $10, $10, 1\n"
        "andi $8, $8, 3\n"
        "dsll $10, $10, 16\n"
        "movz $9, $0, $8\n"
        "or %0, %0, $10\n"
        "dsllv $9, $9, $8\n"
        "dsllv %0, %0, $9\n"
        ".set reorder\n"
        : "=&r"(time)
        : "r"((volatile unsigned int *)0x10001000), "m"(D_01EFFF90.overflows)
        : "$8", "$9", "$10");
    if (interrupts_enabled)
        EIntr();
    return time;
}
