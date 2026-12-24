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
 *   calls. GetTimerSystemTime supplies the count; func_1D9B38 and func_1D9890
 *   are the module's copies of the double division and multiplication.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x09D1D0, one placement
 */
extern long long GetTimerSystemTime(void);
extern double func_1D92C0(long long value);
extern double func_1D97D0(double a, double b);
extern double func_1D9B38(double a, double b);
extern double func_1D9890(double a, double b);
extern long long func_1D90D8(double a);

int sceKernelGetSystemTimeLow__Fv(void)
{
    long long t;
    double x;

    t = GetTimerSystemTime();
    if (t >= 0) {
        x = func_1D92C0(t);
    } else {
        x = func_1D92C0((t & 1) | (long long)((unsigned long long)t >> 1));
        x = func_1D97D0(x, x);
    }
    x = func_1D9B38(x, 147456000.0);
    x = func_1D9890(x, 1000000.0);
    return (int)(func_1D90D8(x) & (long long)(unsigned int)~0U);
}
