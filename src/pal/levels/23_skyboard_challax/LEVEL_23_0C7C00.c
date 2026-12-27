/* RAC5 role
 * Symbol: func_0C7C00
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0C6470 writes D_001D6899, which gates func_124A18 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C8980
 */
void func_027C20(void);
void func_0ADEF0(void *p);
void func_0ADC30(void);
int func_124A18(void *p);
extern int func_0ACDE8(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001C73AC;
extern unsigned char D_001D6899;
extern void *D_001ED970;

void func_0C7C00(void)
{

    func_0ADEF0(D_001C73AC->p1C68);
    func_0ADC30();
    if (D_001D6899 != 0) {
        func_124A18(D_001ED970);
    }
    func_0ACDE8(7);
}
