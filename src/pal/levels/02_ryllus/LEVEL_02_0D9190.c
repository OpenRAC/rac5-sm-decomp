/* RAC5 role
 * Symbol: func_0D9190
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D8348 writes D_002195A9, which gates func_139650. The final calls are
 *   func_13A320 and func_0ACD58.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D9F80
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_00208C2C;
extern unsigned char D_002195A9;
extern void *D_0022F770;

void func_0BDA38(void *value);
void func_0BD778(void);
int func_139650(void *p);
extern int func_0BC930(int index);
int func_13A320(void);
void func_0ACD58(void);
void func_02A878(void);

void func_0D9190(void)
{
    func_0BDA38(D_00208C2C->w1C68);
    func_0BD778();
    if (D_002195A9 != 0) {
        func_139650(D_0022F770);
    }
    func_0BC930(7);
    func_13A320();
    func_0ACD58();

}
