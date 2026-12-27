/* RAC5 role
 * Symbol: func_0BFA08
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CF640 writes D_00203499, which gates func_1332A0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C0768
 */
void func_027488(void);
void func_0A5688(void *p);
void func_0A53E8(void);
int func_10F4D8(void *p);
extern int func_0A4590(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001950B4;
extern unsigned char D_001A4949;
extern void *D_001C3920;

void func_0BFA08(void)
{

    func_0A5688(D_001950B4->p1C68);
    func_0A53E8();
    if (D_001A4949 != 0) {
        func_10F4D8(D_001C3920);
    }
    func_0A4590(7);
}
