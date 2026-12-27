/* RAC5 role
 * Symbol: func_0B2E40
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0B1FF8 writes D_00159269, which gates func_0F2168. The final calls are
 *   func_0F2E38 and func_086D10.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0B3B80
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_00148C2C;
extern unsigned char D_00159269;
extern void *D_0016EF70;

void func_097638(void *value);
void func_097378(void);
int func_0F2168(void *p);
extern int func_096530(int index);
int func_0F2E38(void);
void func_086D10(void);
void func_023888(void);

void func_0B2E40(void)
{
    func_097638(D_00148C2C->w1C68);
    func_097378();
    if (D_00159269 != 0) {
        func_0F2168(D_0016EF70);
    }
    func_096530(7);
    func_0F2E38();
    func_086D10();

}
