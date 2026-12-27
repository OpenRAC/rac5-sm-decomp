/* RAC5 role
 * Symbol: func_0D2E30
 * Name: CloseVendorMenu
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD panels and plays cue seven on leaving the vendor. Runs an
 *   extra update if the vendor action set the change flag.
 * Evidence: func_0D16A0 writes D_00217799, which gates func_1362A0 here. The extra
 *   update's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D3C20
 */
void func_02A3F0(void);
void func_0B9188(void *p);
void func_0B8EC8(void);
int func_1362A0(void *p);
extern int func_0B8080(int a);

struct Ctx {
    unsigned char pad0000[0x1C68];
    void *p1C68;
};

extern struct Ctx *D_002082AC;
extern unsigned char D_00217799;
extern void *D_0022F4F0;

void func_0D2E30(void)
{

    func_0B9188(D_002082AC->p1C68);
    func_0B8EC8();
    if (D_00217799 != 0) {
        func_1362A0(D_0022F4F0);
    }
    func_0B8080(7);
}
