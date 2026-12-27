/* RAC5 role
 * Symbol: func_0C0ED0
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D19B8 writes D_002045E9, which gates func_1332A0. The final calls are
 *   func_133F70 and func_0A6448.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0C1C30
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001A2F34;
extern unsigned char D_001B3919;
extern void *D_001D1A20;

void func_0A5120(void *value);
void func_0A4E80(void);
int func_10EC10(void *p);
extern int func_0A40A8(int index);
int func_10F990(void);
void func_0946D8(void);
void func_0270B8(void);

void func_0C0ED0(void)
{
    func_0A5120(D_001A2F34->w1C68);
    func_0A4E80();
    if (D_001B3919 != 0) {
        func_10EC10(D_001D1A20);
    }
    func_0A40A8(7);
    func_10F990();
    func_0946D8();

}
