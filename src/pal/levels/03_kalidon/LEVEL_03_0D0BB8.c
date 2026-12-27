/* RAC5 role
 * Symbol: func_0D0BB8
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CF428 writes D_0021BB19, which gates func_131668 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0D19A8
 */
void func_029EA8(void);
void func_0B6F10(void *p);
void func_0B6C50(void);
int func_131668(void *p);
extern int func_0B5E08(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_0020C62C;
extern unsigned char D_0021BB19;
extern void *D_002336F0;

void func_0D0BB8(void)
{

    func_0B6F10(D_0020C62C->p1C68);
    func_0B6C50();
    if (D_0021BB19 != 0) {
        func_131668(D_002336F0);
    }
    func_0B5E08(7);
}
