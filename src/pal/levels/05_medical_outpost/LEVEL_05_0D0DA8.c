/* RAC5 role
 * Symbol: func_0D0DA8
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0CFF60 writes D_001F3969, which gates func_12EC18. The final calls are
 *   func_12F8E8 and func_0A4A08.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0D1B88
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001E332C;
extern unsigned char D_001F3969;
extern void *D_002096F0;

void func_0B56D0(void *value);
void func_0B5410(void);
int func_12EC18(void *p);
extern int func_0B45C8(int a);
int func_12F8E8(void);
void func_0A4A08(void);
void func_028D28(void);

void func_0D0DA8(void)
{
    func_0B56D0(D_001E332C->w1C68);
    func_0B5410();
    if (D_001F3969 != 0) {
        func_12EC18(D_002096F0);
    }
    func_0B45C8(7);
    func_12F8E8();
    func_0A4A08();

}
