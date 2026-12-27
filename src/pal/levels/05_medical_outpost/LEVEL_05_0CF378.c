/* RAC5 role
 * Symbol: func_0CF378
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0CDBE8 writes D_001F2819, which gates func_12EC18 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0D0158
 */
void func_028D28(void);
void func_0B56D0(void *p);
void func_0B5410(void);
int func_12EC18(void *p);
extern int func_0B45C8(int a);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_001E332C;
extern unsigned char D_001F2819;
extern void *D_002096F0;

void func_0CF378(void)
{

    func_0B56D0(D_001E332C->p1C68);
    func_0B5410();
    if (D_001F2819 != 0) {
        func_12EC18(D_002096F0);
    }
    func_0B45C8(7);
}
