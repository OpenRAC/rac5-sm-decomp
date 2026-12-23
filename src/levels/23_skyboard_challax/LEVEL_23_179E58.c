/* RAC5 role
 * Symbol: func_179E58
 * Name: NapalmBubble::level_setup
 * Kind: recovered
 * Subsystem: Weapons / Napalm
 * Confidence: high
 * Behavior: Prepares the napalm bubbles at the start of the level. It
 *   creates the two particle groups of the flames with their textures and the
 *   callback that runs over the flames, and loads the sound entry 0x1D.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of NapalmBubble. func_1B31A8 creates two linked
 *   groups and stores their numbers in D_001DBDCC and D_001DBDD0, func_17A0E0
 *   lets every flame hurt what is near it, and func_0E2630 prepares an entry
 *   of an effect table. That the entry holds sounds is not certain.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x179E58; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x179E58 */
typedef struct {
    char pad000[0x1F0];
    unsigned int f1F0;
    int pad1F4;
    unsigned int f1F8;
} Block;

extern Block D_00269200;
extern int D_001DBDCC;
extern int D_001DBDD0;

extern void func_17A0E0(void *particle);
extern void func_0E2630(int index);
extern void func_1B31A8(int *out1, unsigned int flags, int *out2, int a, int b);

void func_179E58(void)
{
    Block *b = &D_00269200;

    func_1B31A8(&D_001DBDCC, (b->f1F0 << 16) | 0x580064D9u, &D_001DBDD0, (b->f1F8 << 16) | 0x580024D9u, (int)func_17A0E0);
    func_0E2630(0x1D);
}
