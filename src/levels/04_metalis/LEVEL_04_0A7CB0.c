/* RAC5 role
 * Symbol: func_0A7CB0
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_203DB0 and
 *   func_203B08 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0A7CB0, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_203538(long long value);
extern double func_203A48(double a, double b);
extern double func_203DB0(double a, double b);
extern double func_203B08(double a, double b);
extern long long func_203350(double a);

long long func_0A7CB0(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_203538(t);
    } else {
        x = func_203538((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_203A48(x, x);
    }
    x = func_203DB0(x, 147456000.0);
    x = func_203B08(x, 1000000.0);
    return func_203350(x);
}
