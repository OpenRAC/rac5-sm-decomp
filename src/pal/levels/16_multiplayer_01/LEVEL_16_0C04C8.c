/* RAC5 role
 * Symbol: func_0C04C8
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CF640 writes D_00203499, which gates func_1332A0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C1228
 */
void func_027B08(void);
void func_0A61A8(void *p);
void func_0A5F08(void);
int func_10FF60(void *p);
extern int func_0A50B0(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001A1AB4;
extern unsigned char D_001B1349;
extern void *D_001D04A0;

void func_0C04C8(void)
{

    func_0A61A8(D_001A1AB4->p1C68);
    func_0A5F08();
    if (D_001B1349 != 0) {
        func_10FF60(D_001D04A0);
    }
    func_0A50B0(7);
}
