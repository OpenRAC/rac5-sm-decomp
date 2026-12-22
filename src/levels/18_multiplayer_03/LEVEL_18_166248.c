/* RAC5 role
 * Symbol: func_166248
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_18DC10 prepares and registers a keyed effect and returns
 *   its handle, func_1946F0 registers two effects and stores both handles, and
 *   func_0D8868 fills the record of an index. The texture numbers come from
 *   D_0024E5C0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x166248; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x166248 */
extern int D_0024E5C0[];
extern unsigned int D_001BF414;
extern unsigned int D_001BF418;
extern int D_001BF41C;
extern int D_001BF420;
extern int D_001BF424;
extern char D_001BF498[];
extern char D_001BFB40[];

extern int func_18DC10(unsigned int, char *, char *, void *);
extern void func_1946F0(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0D8868(int index);

void func_166248(void)
{
    D_001BF414 = (D_001BF414 & 0xF800FFFFu) | ((unsigned int)D_0024E5C0[90] << 16);
    D_001BF418 = (D_001BF418 & 0xF800FFFFu) | ((unsigned int)D_0024E5C0[128] << 16);
    D_001BF424 = func_18DC10(
        ((unsigned int)D_0024E5C0[127] << 16) | 0x800060D9u, D_001BF498, D_001BFB40, 0);
    func_1946F0(&D_001BF41C, D_001BF414, &D_001BF420, D_001BF418, 0);
    func_0D8868(7);
}
