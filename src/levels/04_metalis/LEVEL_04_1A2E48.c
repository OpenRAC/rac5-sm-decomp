/* RAC5 role
 * Symbol: func_1A2E48
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1F9EC8 creates two linked
 *   groups and stores their numbers in D_00221FE4 and D_00221FE8, func_1A30D0
 *   lets every flame hurt what is near it, and func_0F6C80 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A2E48; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A2E48 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_002B25C0;
extern int D_00221FE4;
extern int D_00221FE8;

extern void func_1A30D0(void *particle);
extern void func_0F6C80(int index);
extern void func_1F9EC8(int *out1, unsigned int flags, int *out2, int a, int b);

void func_1A2E48(void)
{
    Block *b = &D_002B25C0;

    func_1F9EC8(&D_00221FE4, (b->f1F0 << 16) | 0x580064D9u, &D_00221FE8, (b->f1F8 << 16) | 0x580024D9u, (int)func_1A30D0);
    func_0F6C80(0x1D);
}
