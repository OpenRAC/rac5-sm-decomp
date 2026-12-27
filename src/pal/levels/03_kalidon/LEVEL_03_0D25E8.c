/* RAC5 role
 * Symbol: func_0D25E8
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D17A0 writes D_0021CC69, which gates func_131668. The final calls are
 *   func_132338 and func_0A61C8.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0D33D8
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_0020C62C;
extern unsigned char D_0021CC69;
extern void *D_002336F0;

void func_0B6F10(void *value);
void func_0B6C50(void);
int func_131668(void *p);
extern int func_0B5E08(int index);
int func_132338(void);
void func_0A61C8(void);
void func_029EA8(void);

void func_0D25E8(void)
{
    func_0B6F10(D_0020C62C->w1C68);
    func_0B6C50();
    if (D_0021CC69 != 0) {
        func_131668(D_002336F0);
    }
    func_0B5E08(7);
    func_132338();
    func_0A61C8();

}
