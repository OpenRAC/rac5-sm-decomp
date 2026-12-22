/* RAC5 role
 * Symbol: func_166EB8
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
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x166EB8; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x166EB8 */
extern int D_0024E5C0[];
extern unsigned int D_001BF4BC;
extern unsigned int D_001BF4C0;
extern int D_001BF4C4;
extern int D_001BF4C8;
extern int D_001BF4CC;
extern char D_001BF540[];
extern char D_001BFB40[];

extern int func_18DC10(unsigned int, char *, char *, void *);
extern void func_1946F0(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0D8868(int index);

void func_166EB8(void)
{
    D_001BF4BC = (D_001BF4BC & 0xF800FFFFu) | ((unsigned int)D_0024E5C0[90] << 16);
    D_001BF4C0 = (D_001BF4C0 & 0xF800FFFFu) | ((unsigned int)D_0024E5C0[128] << 16);
    D_001BF4CC = func_18DC10(
        ((unsigned int)D_0024E5C0[127] << 16) | 0x800060D9u, D_001BF540, D_001BFB40, 0);
    func_1946F0(&D_001BF4C4, D_001BF4BC, &D_001BF4C8, D_001BF4C0, 0);
    func_0D8868(7);
}
