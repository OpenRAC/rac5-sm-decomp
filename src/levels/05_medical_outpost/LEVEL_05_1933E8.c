/* RAC5 role
 * Symbol: func_1933E8
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1C6490 prepares and registers a keyed effect and returns
 *   its handle, func_1D1120 registers two effects and stores both handles, and
 *   func_0EB888 fills the record of an index. The texture numbers come from
 *   D_00283C80. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1933E8; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1933E8 */
extern int D_00283C80[];
extern unsigned int D_001F7954;
extern unsigned int D_001F7958;
extern int D_001F795C;
extern int D_001F7960;
extern int D_001F7964;
extern char D_001F79D8[];
extern char D_001F81F8[];

extern int func_1C6490(unsigned int, char *, char *, void *);
extern void func_1D1120(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0EB888(int index);

void func_1933E8(void)
{
    D_001F7954 = (D_001F7954 & 0xF800FFFFu) | ((unsigned int)D_00283C80[90] << 16);
    D_001F7958 = (D_001F7958 & 0xF800FFFFu) | ((unsigned int)D_00283C80[128] << 16);
    D_001F7964 = func_1C6490(
        ((unsigned int)D_00283C80[127] << 16) | 0x800060D9u, D_001F79D8, D_001F81F8, 0);
    func_1D1120(&D_001F795C, D_001F7954, &D_001F7960, D_001F7958, 0);
    func_0EB888(7);
}
