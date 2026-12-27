/* RAC5 role
 * Symbol: func_0DBD78
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0DA5E8 writes D_0024C359, which gates func_1447D8 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0DCB68
 */
void func_02A628(void);
void func_0C2018(void *p);
void func_0C1D58(void);
int func_1447D8(void *p);
extern int func_0C0F10(int a);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_0023CB2C;
extern unsigned char D_0024C359;
extern void *D_00264470;

void func_0DBD78(void)
{

    func_0C2018(D_0023CB2C->p1C68);
    func_0C1D58();
    if (D_0024C359 != 0) {
        func_1447D8(D_00264470);
    }
    func_0C0F10(7);
}
