/* RAC5 role
 * Symbol: func_0CE080
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CC8F0 writes D_001ED299, which gates func_12C238 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0CEE70
 */
void func_028F18(void);
void func_0B43D8(void *p);
void func_0B4118(void);
int func_12C238(void *p);
extern int func_0B32D0(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001DDDAC;
extern unsigned char D_001ED299;
extern void *D_002043F0;

void func_0CE080(void)
{

    func_0B43D8(D_001DDDAC->p1C68);
    func_0B4118();
    if (D_001ED299 != 0) {
        func_12C238(D_002043F0);
    }
    func_0B32D0(7);
}
