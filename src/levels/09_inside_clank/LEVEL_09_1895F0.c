/* RAC5 role
 * Symbol: func_1895F0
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
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1895F0; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1895F0 */
extern int D_0027F540[];
extern unsigned int D_001F25BC;
extern unsigned int D_001F25C0;
extern int D_001F25C4;
extern int D_001F25C8;
extern int D_001F25CC;
extern char D_001F2640[];
extern char D_001F2F00[];

extern int func_1BF800(unsigned int, char *, char *, void *);
extern void func_1CA490(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0EB628(int index);

void func_1895F0(void)
{
    D_001F25BC = (D_001F25BC & 0xF800FFFFu) | ((unsigned int)D_0027F540[90] << 16);
    D_001F25C0 = (D_001F25C0 & 0xF800FFFFu) | ((unsigned int)D_0027F540[128] << 16);
    D_001F25CC = func_1BF800(
        ((unsigned int)D_0027F540[127] << 16) | 0x800060D9u, D_001F2640, D_001F2F00, 0);
    func_1CA490(&D_001F25C4, D_001F25BC, &D_001F25C8, D_001F25C0, 0);
    func_0EB628(7);
}
