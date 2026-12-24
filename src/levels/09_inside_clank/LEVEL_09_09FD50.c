/* RAC5 role
 * Symbol: func_09FD50
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_1D4A58 and
 *   func_1D47B0 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x09FD50, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_1D41E0(long long value);
extern double func_1D46F0(double a, double b);
extern double func_1D4A58(double a, double b);
extern double func_1D47B0(double a, double b);
extern long long func_1D3FF8(double a);

long long func_09FD50(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_1D41E0(t);
    } else {
        x = func_1D41E0((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_1D46F0(x, x);
    }
    x = func_1D4A58(x, 147456000.0);
    x = func_1D47B0(x, 1000000.0);
    return func_1D3FF8(x);
}
