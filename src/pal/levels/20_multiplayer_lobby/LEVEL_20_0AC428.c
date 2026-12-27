/* RAC5 role
 * Symbol: func_0AC428
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D19B8 writes D_002045E9, which gates func_1332A0. The final calls are
 *   func_133F70 and func_0A6448.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0AD118
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_00104194;
extern unsigned char D_00114B79;
extern void *D_00131510;

void func_090728(void *value);
void func_090488(void);
int func_0E2D48(void *p);
extern int func_08F6B0(int index);
int func_0E3AC8(void);
void func_07FDC0(void);
void func_024610(void);

void func_0AC428(void)
{
    func_090728(D_00104194->w1C68);
    func_090488();
    if (D_00114B79 != 0) {
        func_0E2D48(D_00131510);
    }
    func_08F6B0(7);
    func_0E3AC8();
    func_07FDC0();

}
