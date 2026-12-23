/* RAC5 role
 * Symbol: func_198450
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1E9680 creates two linked
 *   groups and stores their numbers in D_002117CC and D_002117D0, func_1986D8
 *   lets every flame hurt what is near it, and func_0EF088 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x198450; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x198450 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_002A11C0;
extern int D_002117CC;
extern int D_002117D0;

extern void func_1986D8(void *particle);
extern void func_0EF088(int index);
extern void func_1E9680(int *out1, unsigned int flags, int *out2, int a, int b);

void func_198450(void)
{
    Block *b = &D_002A11C0;

    func_1E9680(&D_002117CC, (b->f1F0 << 16) | 0x580064D9u, &D_002117D0, (b->f1F8 << 16) | 0x580024D9u, (int)func_1986D8);
    func_0EF088(0x1D);
}
