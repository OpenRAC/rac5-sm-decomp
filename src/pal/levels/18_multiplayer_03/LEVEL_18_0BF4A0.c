/* RAC5 role
 * Symbol: func_0BF4A0
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CF640 writes D_00203499, which gates func_1332A0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0C0200
 */
void func_0270B8(void);
void func_0A5120(void *p);
void func_0A4E80(void);
int func_10EC10(void *p);
extern int func_0A40A8(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001A2F34;
extern unsigned char D_001B27C9;
extern void *D_001D1A20;

void func_0BF4A0(void)
{

    func_0A5120(D_001A2F34->p1C68);
    func_0A4E80();
    if (D_001B27C9 != 0) {
        func_10EC10(D_001D1A20);
    }
    func_0A40A8(7);
}
