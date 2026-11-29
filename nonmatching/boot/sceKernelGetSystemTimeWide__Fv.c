/* USA SCUS_976.15 boot: sceKernelGetSystemTimeWide__Fv, 0x01E86320.
 * Observed body: 136 bytes, followed by a separate small routine inside the 192-byte interval.
 * Measured 29 November 2026: all 136 body bytes are exact after independent
 * SN linking at the retail address under the rebuilt default GNU route and
 * gnu-ee-trial, with -O2 -G0 and the default GNU assembler.
 * The default tools are rebuilt, not hash-qualified. This is an unaccepted
 * witness: complete-program integration, boundaries, types and qualification
 * require separate review. No promotion or matching credit is claimed here.
 * Reconstructed from the retail boot. Same computation as the sister
 * sceKernelGetSystemTimeLow__Fv, but the full 64-bit result is returned:
 * the bus-clock tick count is converted to double, divided by 147456000 and
 * multiplied by 1000000, then converted back to unsigned 64 bits.
 * The two double constants are written as their 64-bit patterns passed to
 * the soft-float helpers, so the GNU assembler emits them inline like retail.
 */
extern unsigned long long GetTimerSystemTime(void);
extern double dpdiv(double, unsigned long long);
extern double dpmul(double, unsigned long long);
extern unsigned long long __fixunsdfdi(double);

unsigned long long sceKernelGetSystemTimeWide__Fv(void) {
    unsigned long long ticks = GetTimerSystemTime();

    return __fixunsdfdi(dpmul(dpdiv((double)ticks, 0x41A1940000000000ULL),
                              0x412E848000000000ULL));
}
