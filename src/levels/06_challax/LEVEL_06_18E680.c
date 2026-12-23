/* RAC5 role
 * Symbol: func_18E680
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1CF570 creates two linked
 *   groups and stores their numbers in D_001F79AC and D_001F79B0, func_18E908
 *   lets every flame hurt what is near it, and func_0E8808 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x18E680; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x18E680 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_00284B40;
extern int D_001F79AC;
extern int D_001F79B0;

extern void func_18E908(void *particle);
extern void func_0E8808(int index);
extern void func_1CF570(int *out1, unsigned int flags, int *out2, int a, int b);

void func_18E680(void)
{
    Block *b = &D_00284B40;

    func_1CF570(&D_001F79AC, (b->f1F0 << 16) | 0x580064D9u, &D_001F79B0, (b->f1F8 << 16) | 0x580024D9u, (int)func_18E908);
    func_0E8808(0x1D);
}
