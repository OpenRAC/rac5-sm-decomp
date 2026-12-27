/* RAC5 role
 * Symbol: func_0CA710
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0C8F80 writes D_001D4119, which gates func_128DA0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0CB4A0
 */
void func_0275F0(void);
void func_0B09B8(void *p);
void func_0B06F8(void);
int func_128DA0(void *p);
extern int func_0AF8B0(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001C4C2C;
extern unsigned char D_001D4119;
extern void *D_001EB570;

void func_0CA710(void)
{

    func_0B09B8(D_001C4C2C->p1C68);
    func_0B06F8();
    if (D_001D4119 != 0) {
        func_128DA0(D_001EB570);
    }
    func_0AF8B0(7);
}
