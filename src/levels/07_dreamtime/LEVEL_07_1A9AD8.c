/* RAC5 role
 * Symbol: func_1A9AD8
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1F26A0 creates two linked
 *   groups and stores their numbers in D_0021D504 and D_0021D508, func_1A9D60
 *   lets every flame hurt what is near it, and func_0F0548 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A9AD8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1A9AD8 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_002AD6C0;
extern int D_0021D504;
extern int D_0021D508;

extern void func_1A9D60(void *particle);
extern void func_0F0548(int index);
extern void func_1F26A0(int *out1, unsigned int flags, int *out2, int a, int b);

void func_1A9AD8(void)
{
    Block *b = &D_002AD6C0;

    func_1F26A0(&D_0021D504, (b->f1F0 << 16) | 0x580064D9u, &D_0021D508, (b->f1F8 << 16) | 0x580024D9u, (int)func_1A9D60);
    func_0F0548(0x1D);
}
