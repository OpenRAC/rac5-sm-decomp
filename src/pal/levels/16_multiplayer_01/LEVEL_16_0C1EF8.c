/* RAC5 role
 * Symbol: func_0C1EF8
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D19B8 writes D_002045E9, which gates func_1332A0. The final calls are
 *   func_133F70 and func_0A6448.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C2C58
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001A1AB4;
extern unsigned char D_001B2499;
extern void *D_001D04A0;

void func_0A61A8(void *value);
void func_0A5F08(void);
int func_10FF60(void *p);
extern int func_0A50B0(int index);
int func_110CE0(void);
void func_0956C8(void);
void func_027B08(void);

void func_0C1EF8(void)
{
    func_0A61A8(D_001A1AB4->w1C68);
    func_0A5F08();
    if (D_001B2499 != 0) {
        func_10FF60(D_001D04A0);
    }
    func_0A50B0(7);
    func_110CE0();
    func_0956C8();

}
