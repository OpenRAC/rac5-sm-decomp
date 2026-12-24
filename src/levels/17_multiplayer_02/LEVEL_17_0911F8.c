/* RAC5 role
 * Symbol: func_0911F8
 * Name: sceKernelGetSystemTimeWide
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as a 64-bit value,
 *   converted in double arithmetic from the bus clock count at 147456000
 *   ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeWide__Fv: every word is equal but the targets of
 *   the calls. GetTimerSystemTime supplies the count; func_189CD8 and
 *   func_189A30 are the module's copies of the double division and
 *   multiplication.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0911F8, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_189460(long long value);
extern double func_189970(double a, double b);
extern double func_189CD8(double a, double b);
extern double func_189A30(double a, double b);
extern long long func_189278(double a);

long long func_0911F8(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_189460(t);
    } else {
        x = func_189460((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_189970(x, x);
    }
    x = func_189CD8(x, 147456000.0);
    x = func_189A30(x, 1000000.0);
    return func_189278(x);
}
