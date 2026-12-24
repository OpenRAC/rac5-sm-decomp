/* RAC5 role
 * Symbol: func_0997E0
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_1BE030 and
 *   func_1BDD88 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0997E0, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_1BD7B8(long long value);
extern double func_1BDCC8(double a, double b);
extern double func_1BE030(double a, double b);
extern double func_1BDD88(double a, double b);
extern long long func_1BD5D0(double a);

long long func_0997E0(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_1BD7B8(t);
    } else {
        x = func_1BD7B8((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_1BDCC8(x, x);
    }
    x = func_1BE030(x, 147456000.0);
    x = func_1BDD88(x, 1000000.0);
    return func_1BD5D0(x);
}
