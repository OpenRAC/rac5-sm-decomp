/* RAC5 role
 * Symbol: func_090D10
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_197B30 and
 *   func_197888 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x090D10, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_1972B8(long long value);
extern double func_1977C8(double a, double b);
extern double func_197B30(double a, double b);
extern double func_197888(double a, double b);
extern long long func_1970D0(double a);

long long func_090D10(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_1972B8(t);
    } else {
        x = func_1972B8((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_1977C8(x, x);
    }
    x = func_197B30(x, 147456000.0);
    x = func_197888(x, 1000000.0);
    return func_1970D0(x);
}
