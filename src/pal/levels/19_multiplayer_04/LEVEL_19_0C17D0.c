/* RAC5 role
 * Symbol: func_0C17D0
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D19B8 writes D_002045E9, which gates func_1332A0. The final calls are
 *   func_133F70 and func_0A6448.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C2530
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001A2C34;
extern unsigned char D_001B3619;
extern void *D_001D16A0;

void func_0A5A20(void *value);
void func_0A5780(void);
int func_110600(void *p);
extern int func_0A4928(int index);
int func_111380(void);
void func_094F58(void);
void func_0276B0(void);

void func_0C17D0(void)
{
    func_0A5A20(D_001A2C34->w1C68);
    func_0A5780();
    if (D_001B3619 != 0) {
        func_110600(D_001D16A0);
    }
    func_0A4928(7);
    func_111380();
    func_094F58();

}
