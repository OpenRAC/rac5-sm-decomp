/* RAC5 role
 * Symbol: func_197B58
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1E1D28 creates two linked
 *   groups and stores their numbers in D_002088FC and D_00208900, func_197DE0
 *   lets every flame hurt what is near it, and func_0EF748 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x197B58; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x197B58 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_00297DC0;
extern int D_002088FC;
extern int D_00208900;

extern void func_197DE0(void *particle);
extern void func_0EF748(int index);
extern void func_1E1D28(int *out1, unsigned int flags, int *out2, int a, int b);

void func_197B58(void)
{
    Block *b = &D_00297DC0;

    func_1E1D28(&D_002088FC, (b->f1F0 << 16) | 0x580064D9u, &D_00208900, (b->f1F8 << 16) | 0x580024D9u, (int)func_197DE0);
    func_0EF748(0x1D);
}
