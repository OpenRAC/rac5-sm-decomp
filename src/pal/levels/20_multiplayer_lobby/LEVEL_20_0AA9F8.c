/* RAC5 role
 * Symbol: func_0AA9F8
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CF640 writes D_00203499, which gates func_1332A0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0AB6E8
 */
void func_024610(void);
void func_090728(void *p);
void func_090488(void);
int func_0E2D48(void *p);
extern int func_08F6B0(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_00104194;
extern unsigned char D_00113A29;
extern void *D_00131510;

void func_0AA9F8(void)
{

    func_090728(D_00104194->p1C68);
    func_090488();
    if (D_00113A29 != 0) {
        func_0E2D48(D_00131510);
    }
    func_08F6B0(7);
}
