/* RAC5 role
 * Symbol: func_0B1410
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0AFC80 writes D_00158119, which gates func_0F2168 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0B2150
 */
void func_023888(void);
void func_097638(void *p);
void func_097378(void);
int func_0F2168(void *p);
extern int func_096530(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_00148C2C;
extern unsigned char D_00158119;
extern void *D_0016EF70;

void func_0B1410(void)
{

    func_097638(D_00148C2C->p1C68);
    func_097378();
    if (D_00158119 != 0) {
        func_0F2168(D_0016EF70);
    }
    func_096530(7);
}
