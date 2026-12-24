/* RAC5 role
 * Symbol: sceKernelGetSystemTimeLow__Fv
 * Name: sceKernelGetSystemTimeLow
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds, the lower 32 bits,
 *   converted from the bus clock count at 147456000 ticks per second.
 * Evidence: The boot symbol table names this address. GetTimerSystemTime
 *   supplies the count. sceKernelGetSystemTimeWide__Fv makes the same
 *   conversion and returns all 64 bits.
 * Scope: SCUS_976.15, BOOT 0x01E86280, one placement
 */

/* USA boot 0x01E86280, 160 bytes. The conversion is written in double
 * arithmetic, which the compiler turns into library calls. It needs the SN
 * assembler: that one writes both constants into the code, as retail has them,
 * and the pinned GNU assembler loads them from a table.
 */
extern unsigned long long GetTimerSystemTime(void);

int sceKernelGetSystemTimeLow__Fv(void) {
    unsigned long long ticks = GetTimerSystemTime();
    unsigned long long microseconds = (unsigned long long)((double)ticks / 147456000.0 * 1000000.0);

    return (int)(microseconds & 0xFFFFFFFF);
}
