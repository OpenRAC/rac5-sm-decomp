/* RAC5 role
 * Symbol: func_0BFDA0
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CF640 writes D_00203499, which gates func_1332A0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C0B00
 */
void func_0276B0(void);
void func_0A5A20(void *p);
void func_0A5780(void);
int func_110600(void *p);
extern int func_0A4928(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001A2C34;
extern unsigned char D_001B24C9;
extern void *D_001D16A0;

void func_0BFDA0(void)
{

    func_0A5A20(D_001A2C34->p1C68);
    func_0A5780();
    if (D_001B24C9 != 0) {
        func_110600(D_001D16A0);
    }
    func_0A4928(7);
}
