/* RAC5 role
 * Symbol: func_007A58
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_023B70 and
 *   func_0238C8 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x007A58, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_0232F8(long long value);
extern double func_023808(double a, double b);
extern double func_023B70(double a, double b);
extern double func_0238C8(double a, double b);
extern long long func_023110(double a);

long long func_007A58(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_0232F8(t);
    } else {
        x = func_0232F8((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_023808(x, x);
    }
    x = func_023B70(x, 147456000.0);
    x = func_0238C8(x, 1000000.0);
    return func_023110(x);
}
