/* USA boot SCUS_976.15 at 0x01E66D18. Reconstructed from the retail boot. */
extern unsigned char D_01EDDAAC;
extern void SYSTEM_BeginFrame__Fb(unsigned char mode);
extern void DRAW_BeginUpdate__Fv(void);
extern void SetMirroring__Q34scee3Psp3Gumb(unsigned char value);

void func_01E66D18(void)
{
    if (D_01EDDAAC != 0) {
        SYSTEM_BeginFrame__Fb(0);
        DRAW_BeginUpdate__Fv();
        SetMirroring__Q34scee3Psp3Gumb(0);
    }
}
