/* RAC5 role
 * Symbol: func_0D8098
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D7250 writes D_0021DAA9, which gates func_13F720. The final calls are
 *   func_1403F0 and func_0AB658.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D8E88
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_0020D12C;
extern unsigned char D_0021DAA9;
extern void *D_00234170;

void func_0BC930(void *value);
void func_0BC670(void);
int func_13F720(void *p);
extern int func_0BB828(int index);
int func_1403F0(void);
void func_0AB658(void);
void func_029B58(void);

void func_0D8098(void)
{
    func_0BC930(D_0020D12C->w1C68);
    func_0BC670();
    if (D_0021DAA9 != 0) {
        func_13F720(D_00234170);
    }
    func_0BB828(7);
    func_1403F0();
    func_0AB658();

}
