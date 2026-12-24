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
 *   calls. GetTimerSystemTime supplies the count; func_203280 and func_202FD8
 *   are the module's copies of the double division and multiplication.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0A2780, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_202A08(long long value);
extern double func_202F18(double a, double b);
extern double func_203280(double a, double b);
extern double func_202FD8(double a, double b);
extern long long func_202820(double a);

int sceKernelGetSystemTimeLow__Fv(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_202A08(t);
    } else {
        x = func_202A08((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_202F18(x, x);
    }
    x = func_203280(x, 147456000.0);
    x = func_202FD8(x, 1000000.0);
    return (int)(func_202820(x) & (long long)(unsigned int)~0U);
}
