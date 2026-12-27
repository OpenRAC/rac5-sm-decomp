/* RAC5 role
 * Symbol: func_0D3C40
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D2DF8 writes D_0020D5E9, which gates func_131120. The final calls are
 *   func_131DF0 and func_0A7560.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D4A30
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001FCFAC;
extern unsigned char D_0020D5E9;
extern void *D_00223780;

void func_0B83A8(void *value);
void func_0B80E8(void);
int func_131120(void *p);
extern int func_0B71F8(int index);
int func_131DF0(void);
void func_0A7560(void);
void func_029E88(void);

void func_0D3C40(void)
{
    func_0B83A8(D_001FCFAC->w1C68);
    func_0B80E8();
    if (D_0020D5E9 != 0) {
        func_131120(D_00223780);
    }
    func_0B71F8(7);
    func_131DF0();
    func_0A7560();

}
