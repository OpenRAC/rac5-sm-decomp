/* RAC5 role
 * Symbol: func_194848
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1D1120 creates two linked
 *   groups and stores their numbers in D_001F7AA4 and D_001F7AA8, func_194AD0
 *   lets every flame hurt what is near it, and func_0EB888 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x194848; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x194848 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_00283C80;
extern int D_001F7AA4;
extern int D_001F7AA8;

extern void func_194AD0(void *particle);
extern void func_0EB888(int index);
extern void func_1D1120(int *out1, unsigned int flags, int *out2, int a, int b);

void func_194848(void)
{
    Block *b = &D_00283C80;

    func_1D1120(&D_001F7AA4, (b->f1F0 << 16) | 0x580064D9u, &D_001F7AA8, (b->f1F8 << 16) | 0x580024D9u, (int)func_194AD0);
    func_0EB888(0x1D);
}
