/* RAC5 role
 * Symbol: func_0C1438
 * Name: CloseModShop
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Restores the HUD, plays the exit cue and releases the shop display
 *   resources. Runs an extra update if a mod changed.
 * Evidence: func_0D19B8 writes D_002045E9, which gates func_1332A0. The final calls are
 *   func_133F70 and func_0A6448.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C2198
 */
struct G22 {
    char pad0[0x1C68];
    void *w1C68;
};

extern struct G22 *D_001950B4;
extern unsigned char D_001A5A99;
extern void *D_001C3920;

void func_0A5688(void *value);
void func_0A53E8(void);
int func_10F4D8(void *p);
extern int func_0A4590(int index);
int func_110258(void);
void func_094BC0(void);
void func_027488(void);

void func_0C1438(void)
{
    func_0A5688(D_001950B4->w1C68);
    func_0A53E8();
    if (D_001A5A99 != 0) {
        func_10F4D8(D_001C3920);
    }
    func_0A4590(7);
    func_110258();
    func_094BC0();

}
