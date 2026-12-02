/* USA SCUS_976.15, 0x01E66CB8, 96-byte body.
 * Shuts down the four transition handlers and releases the graphics power
 * lock when active.
 */
extern unsigned char D_01EDDAAC;
extern void MCPTRANS_Shutdown__Fv(void);
extern void MCPTRANS_SHRINK_Shutdown__Fv(void);
extern void MCPTRANS_FALL_Shutdown__Fv(void);
extern void MCPTRANS_DREAM_Shutdown__Fv(void);
extern int sceGsSyncPath(int, int);
extern int sceGsSyncV(int);
extern void MCPI_PowerUnlock__Fv(void);

void func_01E66CB8(void)
{
    MCPTRANS_Shutdown__Fv();
    MCPTRANS_SHRINK_Shutdown__Fv();
    MCPTRANS_FALL_Shutdown__Fv();
    MCPTRANS_DREAM_Shutdown__Fv();
    if (D_01EDDAAC) {
        sceGsSyncPath(0, 0);
        sceGsSyncV(0);
        D_01EDDAAC = 0;
        MCPI_PowerUnlock__Fv();
    }
}
