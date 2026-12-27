/* RAC5 role
 * Symbol: func_0D2210
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0D0A80 writes D_0020C499, which gates func_131120 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D3000
 */
void func_029E88(void);
void func_0B83A8(void *p);
void func_0B80E8(void);
int func_131120(void *p);
extern int func_0B71F8(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001FCFAC;
extern unsigned char D_0020C499;
extern void *D_00223780;

void func_0D2210(void)
{

    func_0B83A8(D_001FCFAC->p1C68);
    func_0B80E8();
    if (D_0020C499 != 0) {
        func_131120(D_00223780);
    }
    func_0B71F8(7);
}
