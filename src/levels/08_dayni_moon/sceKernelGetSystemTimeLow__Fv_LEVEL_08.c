/* RAC5 role
 * Symbol: sceKernelGetSystemTimeLow__Fv
 * Name: sceKernelGetSystemTimeLow
 * Kind: recovered
 * Subsystem: Kernel / Timers
 * Confidence: high
 * Behavior: Returns the time since start in microseconds as the lower 32
 *   bits, converted in double arithmetic from the bus clock count at
 *   147456000 ticks per second.
 * Evidence: The boot program contains the same routine under the symbol
 *   sceKernelGetSystemTimeLow__Fv: every word is equal but the targets of the
 *   calls. GetTimerSystemTime supplies the count; func_233778 and func_2334D0
 *   are the module's copies of the double division and multiplication.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0AD2F8, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_232F00(long long value);
extern double func_233410(double a, double b);
extern double func_233778(double a, double b);
extern double func_2334D0(double a, double b);
extern long long func_232D18(double a);

int sceKernelGetSystemTimeLow__Fv(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_232F00(t);
    } else {
        x = func_232F00((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_233410(x, x);
    }
    x = func_233778(x, 147456000.0);
    x = func_2334D0(x, 1000000.0);
    return (int)(func_232D18(x) & (long long)(unsigned int)~0U);
}
