/* RAC5 role
 * Symbol: sceKernelGetSystemTimeWide__Fv
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted from the bus clock count at 147456000 ticks per second.
 * Evidence: The boot symbol table names this address. GetTimerSystemTime
 *   supplies the count. sceKernelGetSystemTimeLow__Fv makes the same
 *   conversion and returns the lower half.
 * Scope: SCUS_976.15, BOOT 0x01E86320, one placement
 */

/* USA boot 0x01E86320, 136 bytes. The conversion is written in double
 * arithmetic, which the compiler turns into library calls.
 */
extern unsigned long long GetTimerSystemTime(void);

unsigned long long sceKernelGetSystemTimeWide__Fv(void) {
    unsigned long long ticks = GetTimerSystemTime();

    return (unsigned long long)((double)ticks / 147456000.0 * 1000000.0);
}
