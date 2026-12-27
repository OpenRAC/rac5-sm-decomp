/* RAC5 role
 * Symbol: func_0C9630
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0C87E8 writes D_001D79E9, which gates func_124A18. The final calls are
 *   func_1256E8 and func_09D1B8.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0CA3B0
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001C73AC;
extern unsigned char D_001D79E9;
extern void *D_001ED970;

void func_0ADEF0(void *value);
void func_0ADC30(void);
int func_124A18(void *p);
extern int func_0ACDE8(int index);
int func_1256E8(void);
void func_09D1B8(void);
void func_027C20(void);

void func_0C9630(void)
{
    func_0ADEF0(D_001C73AC->w1C68);
    func_0ADC30();
    if (D_001D79E9 != 0) {
        func_124A18(D_001ED970);
    }
    func_0ACDE8(7);
    func_1256E8();
    func_09D1B8();

}
