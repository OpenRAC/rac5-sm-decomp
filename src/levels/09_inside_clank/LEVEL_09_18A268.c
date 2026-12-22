/* RAC5 role
 * Symbol: func_18A268
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1BF800 prepares and registers a keyed effect and returns
 *   its handle, func_1CA490 registers two effects and stores both handles, and
 *   func_0EB628 fills the record of an index. The texture numbers come from
 *   D_0027F540. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18A268; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x18A268 */
extern int D_0027F540[];
extern unsigned int D_001F2664;
extern unsigned int D_001F2668;
extern int D_001F266C;
extern int D_001F2670;
extern int D_001F2674;
extern char D_001F26E8[];
extern char D_001F2F00[];

extern int func_1BF800(unsigned int, char *, char *, void *);
extern void func_1CA490(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0EB628(int index);

void func_18A268(void)
{
    D_001F2664 = (D_001F2664 & 0xF800FFFFu) | ((unsigned int)D_0027F540[90] << 16);
    D_001F2668 = (D_001F2668 & 0xF800FFFFu) | ((unsigned int)D_0027F540[128] << 16);
    D_001F2674 = func_1BF800(
        ((unsigned int)D_0027F540[127] << 16) | 0x800060D9u, D_001F26E8, D_001F2F00, 0);
    func_1CA490(&D_001F266C, D_001F2664, &D_001F2670, D_001F2668, 0);
    func_0EB628(7);
}
