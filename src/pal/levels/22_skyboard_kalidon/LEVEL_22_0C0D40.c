/* RAC5 role
 * Symbol: func_0C0D40
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0BFEF8 writes D_00163969, which gates func_10A770. The final calls are
 *   func_10B440 and func_094A58.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C1AC0
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_0015332C;
extern unsigned char D_00163969;
extern void *D_00177C70;

void func_0A5678(void *value);
void func_0A53B8(void);
int func_10A770(void *p);
extern int func_0A4570(int index);
int func_10B440(void);
void func_094A58(void);
void func_024648(void);

void func_0C0D40(void)
{
    func_0A5678(D_0015332C->w1C68);
    func_0A53B8();
    if (D_00163969 != 0) {
        func_10A770(D_00177C70);
    }
    func_0A4570(7);
    func_10B440();
    func_094A58();

}
