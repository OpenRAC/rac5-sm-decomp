/* RAC5 role
 * Symbol: func_0CB6D0
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0C9F40 writes D_001F2399, which gates func_129970 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0CC4B0
 */
void func_028498(void);
void func_0B19F8(void *p);
void func_0B1738(void);
int func_129970(void *p);
extern int func_0B0848(int a);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001E2EAC;
extern unsigned char D_001F2399;
extern void *D_00209670;

void func_0CB6D0(void)
{

    func_0B19F8(D_001E2EAC->p1C68);
    func_0B1738();
    if (D_001F2399 != 0) {
        func_129970(D_00209670);
    }
    func_0B0848(7);
}
