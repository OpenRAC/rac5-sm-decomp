/* RAC5 role
 * Symbol: func_1AE128
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1F69C0 creates two linked
 *   groups and stores their numbers in D_0021D93C and D_0021D940, func_1AE3B0
 *   lets every flame hurt what is near it, and func_0F58F8 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AE128; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1AE128 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_002AF2C0;
extern int D_0021D93C;
extern int D_0021D940;

extern void func_1AE3B0(void *particle);
extern void func_0F58F8(int index);
extern void func_1F69C0(int *out1, unsigned int flags, int *out2, int a, int b);

void func_1AE128(void)
{
    Block *b = &D_002AF2C0;

    func_1F69C0(&D_0021D93C, (b->f1F0 << 16) | 0x580064D9u, &D_0021D940, (b->f1F8 << 16) | 0x580024D9u, (int)func_1AE3B0);
    func_0F58F8(0x1D);
}
