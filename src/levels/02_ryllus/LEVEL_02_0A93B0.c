/* RAC5 role
 * Symbol: func_0A93B0
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_1FF888 and
 *   func_1FF5E0 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0A93B0, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_1FF010(long long value);
extern double func_1FF520(double a, double b);
extern double func_1FF888(double a, double b);
extern double func_1FF5E0(double a, double b);
extern long long func_1FEE28(double a);

long long func_0A93B0(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_1FF010(t);
    } else {
        x = func_1FF010((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_1FF520(x, x);
    }
    x = func_1FF888(x, 147456000.0);
    x = func_1FF5E0(x, 1000000.0);
    return func_1FEE28(x);
}
