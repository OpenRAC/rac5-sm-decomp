/* RAC5 role
 * Symbol: func_162AF0
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_18C770 prepares and registers a keyed effect and returns
 *   its handle, func_193250 registers two effects and stores both handles, and
 *   func_0DAAA8 fills the record of an index. The texture numbers come from
 *   D_0024E240. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x162AF0; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x162AF0 */
extern int D_0024E240[];
extern unsigned int D_001BDE54;
extern unsigned int D_001BDE58;
extern int D_001BDE5C;
extern int D_001BDE60;
extern int D_001BDE64;
extern char D_001BDED8[];
extern char D_001BE580[];

extern int func_18C770(unsigned int, char *, char *, void *);
extern void func_193250(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0DAAA8(int index);

void func_162AF0(void)
{
    D_001BDE54 = (D_001BDE54 & 0xF800FFFFu) | ((unsigned int)D_0024E240[90] << 16);
    D_001BDE58 = (D_001BDE58 & 0xF800FFFFu) | ((unsigned int)D_0024E240[128] << 16);
    D_001BDE64 = func_18C770(
        ((unsigned int)D_0024E240[127] << 16) | 0x800060D9u, D_001BDED8, D_001BE580, 0);
    func_193250(&D_001BDE5C, D_001BDE54, &D_001BDE60, D_001BDE58, 0);
    func_0DAAA8(7);
}
