/* RAC5 role
 * Symbol: func_0910B0
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_149FA8 and
 *   func_149D00 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0910B0, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_149730(long long value);
extern double func_149C40(double a, double b);
extern double func_149FA8(double a, double b);
extern double func_149D00(double a, double b);
extern long long func_149548(double a);

long long func_0910B0(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_149730(t);
    } else {
        x = func_149730((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_149C40(x, x);
    }
    x = func_149FA8(x, 147456000.0);
    x = func_149D00(x, 1000000.0);
    return func_149548(x);
}
