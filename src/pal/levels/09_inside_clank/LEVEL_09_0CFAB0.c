/* RAC5 role
 * Symbol: func_0CFAB0
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0CEC68 writes D_001EE3E9, which gates func_12C238. The final calls are
 *   func_12CF08 and func_0A36F8.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D08A0
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001DDDAC;
extern unsigned char D_001EE3E9;
extern void *D_002043F0;

void func_0B43D8(void *value);
void func_0B4118(void);
int func_12C238(void *p);
extern int func_0B32D0(int index);
int func_12CF08(void);
void func_0A36F8(void);
void func_028F18(void);

void func_0CFAB0(void)
{
    func_0B43D8(D_001DDDAC->w1C68);
    func_0B4118();
    if (D_001EE3E9 != 0) {
        func_12C238(D_002043F0);
    }
    func_0B32D0(7);
    func_12CF08();
    func_0A36F8();

}
