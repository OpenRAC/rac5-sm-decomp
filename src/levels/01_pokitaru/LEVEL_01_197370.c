/* RAC5 role
 * Symbol: func_197370
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1D7098 prepares and registers a keyed effect and returns
 *   its handle, func_1E1D28 registers two effects and stores both handles, and
 *   func_0EF748 fills the record of an index. The texture numbers come from
 *   D_00297DC0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x197370; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x197370 */
extern int D_00297DC0[];
extern unsigned int D_00208854;
extern unsigned int D_00208858;
extern int D_0020885C;
extern int D_00208860;
extern int D_00208864;
extern char D_002088D8[];
extern char D_00209280[];

extern int func_1D7098(unsigned int, char *, char *, void *);
extern void func_1E1D28(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0EF748(int index);

void func_197370(void)
{
    D_00208854 = (D_00208854 & 0xF800FFFFu) | ((unsigned int)D_00297DC0[90] << 16);
    D_00208858 = (D_00208858 & 0xF800FFFFu) | ((unsigned int)D_00297DC0[128] << 16);
    D_00208864 = func_1D7098(
        ((unsigned int)D_00297DC0[127] << 16) | 0x800060D9u, D_002088D8, D_00209280, 0);
    func_1E1D28(&D_0020885C, D_00208854, &D_00208860, D_00208858, 0);
    func_0EF748(7);
}
