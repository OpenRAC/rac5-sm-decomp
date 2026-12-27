/* RAC5 role
 * Symbol: func_0D7760
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0D5FD0 writes D_00218459, which gates func_139650 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D8550
 */
void func_02A878(void);
void func_0BDA38(void *p);
void func_0BD778(void);
int func_139650(void *p);
extern int func_0BC930(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_00208C2C;
extern unsigned char D_00218459;
extern void *D_0022F770;

void func_0D7760(void)
{

    func_0BDA38(D_00208C2C->p1C68);
    func_0BD778();
    if (D_00218459 != 0) {
        func_139650(D_0022F770);
    }
    func_0BC930(7);
}
