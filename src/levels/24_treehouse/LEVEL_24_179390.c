/* RAC5 role
 * Symbol: func_179390
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1B3578 creates two linked
 *   groups and stores their numbers in D_001D988C and D_001D9890, func_179618
 *   lets every flame hurt what is near it, and func_0E7358 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x179390; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x179390 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_00263C80;
extern int D_001D988C;
extern int D_001D9890;

extern void func_179618(void *particle);
extern void func_0E7358(int index);
extern void func_1B3578(int *out1, unsigned int flags, int *out2, int a, int b);

void func_179390(void)
{
    Block *b = &D_00263C80;

    func_1B3578(&D_001D988C, (b->f1F0 << 16) | 0x580064D9u, &D_001D9890, (b->f1F8 << 16) | 0x580024D9u, (int)func_179618);
    func_0E7358(0x1D);
}
