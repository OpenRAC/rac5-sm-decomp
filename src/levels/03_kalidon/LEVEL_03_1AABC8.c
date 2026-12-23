/* RAC5 role
 * Symbol: func_1AABC8
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1F8CB8 creates two linked
 *   groups and stores their numbers in D_002218AC and D_002218B0, func_1AAE50
 *   lets every flame hurt what is near it, and func_0EDFE0 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1AABC8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1AABC8 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_002B2C40;
extern int D_002218AC;
extern int D_002218B0;

extern void func_1AAE50(void *particle);
extern void func_0EDFE0(int index);
extern void func_1F8CB8(int *out1, unsigned int flags, int *out2, int a, int b);

void func_1AABC8(void)
{
    Block *b = &D_002B2C40;

    func_1F8CB8(&D_002218AC, (b->f1F0 << 16) | 0x580064D9u, &D_002218B0, (b->f1F8 << 16) | 0x580024D9u, (int)func_1AAE50);
    func_0EDFE0(0x1D);
}
