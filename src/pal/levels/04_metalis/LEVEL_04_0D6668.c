/* RAC5 role
 * Symbol: func_0D6668
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0D4ED8 writes D_0021C959, which gates func_13F720 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D7458
 */
void func_029B58(void);
void func_0BC930(void *p);
void func_0BC670(void);
int func_13F720(void *p);
extern int func_0BB828(int index);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_0020D12C;
extern unsigned char D_0021C959;
extern void *D_00234170;

void func_0D6668(void)
{

    func_0BC930(D_0020D12C->p1C68);
    func_0BC670();
    if (D_0021C959 != 0) {
        func_13F720(D_00234170);
    }
    func_0BB828(7);
}
