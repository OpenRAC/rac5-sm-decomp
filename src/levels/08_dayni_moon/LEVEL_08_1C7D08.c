/* RAC5 role
 * Symbol: func_1C7D08
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_2254D0 creates two linked
 *   groups and stores their numbers in D_00252024 and D_00252028, func_1C7F90
 *   lets every flame hurt what is near it, and func_0FB190 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C7D08; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1C7D08 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_002E7040;
extern int D_00252024;
extern int D_00252028;

extern void func_1C7F90(void *particle);
extern void func_0FB190(int index);
extern void func_2254D0(int *out1, unsigned int flags, int *out2, int a, int b);

void func_1C7D08(void)
{
    Block *b = &D_002E7040;

    func_2254D0(&D_00252024, (b->f1F0 << 16) | 0x580064D9u, &D_00252028, (b->f1F8 << 16) | 0x580024D9u, (int)func_1C7F90);
    func_0FB190(0x1D);
}
