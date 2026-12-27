/* RAC5 role
 * Symbol: func_0DD7A8
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0DC960 writes D_0024D4A9, which gates func_1447D8. The final calls are
 *   func_1454A8 and func_0B0D40.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0DE598
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_0023CB2C;
extern unsigned char D_0024D4A9;
extern void *D_00264470;

void func_0C2018(void *value);
void func_0C1D58(void);
int func_1447D8(void *p);
extern int func_0C0F10(int a);
int func_1454A8(void);
void func_0B0D40(void);
void func_02A628(void);

void func_0DD7A8(void)
{
    func_0C2018(D_0023CB2C->w1C68);
    func_0C1D58();
    if (D_0024D4A9 != 0) {
        func_1447D8(D_00264470);
    }
    func_0C0F10(7);
    func_1454A8();
    func_0B0D40();

}
