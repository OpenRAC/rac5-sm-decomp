/* RAC5 role
 * Symbol: func_0BF310
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0BDB80 writes D_00162819, which gates func_10A770 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C0090
 */
void func_024648(void);
void func_0A5678(void *p);
void func_0A53B8(void);
int func_10A770(void *p);
extern int func_0A4570(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_0015332C;
extern unsigned char D_00162819;
extern void *D_00177C70;

void func_0BF310(void)
{

    func_0A5678(D_0015332C->p1C68);
    func_0A53B8();
    if (D_00162819 != 0) {
        func_10A770(D_00177C70);
    }
    func_0A4570(7);
}
