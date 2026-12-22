/* RAC5 role
 * Symbol: func_177F30
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1A8E00 prepares and registers a keyed effect and returns
 *   its handle, func_1B3578 registers two effects and stores both handles, and
 *   func_0E7358 fills the record of an index. The texture numbers come from
 *   D_00263C80. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x177F30; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x177F30 */
extern int D_00263C80[];
extern unsigned int D_001D973C;
extern unsigned int D_001D9740;
extern int D_001D9744;
extern int D_001D9748;
extern int D_001D974C;
extern char D_001D97C0[];
extern char D_001DA0E8[];

extern int func_1A8E00(unsigned int, char *, char *, void *);
extern void func_1B3578(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0E7358(int index);

void func_177F30(void)
{
    D_001D973C = (D_001D973C & 0xF800FFFFu) | ((unsigned int)D_00263C80[90] << 16);
    D_001D9740 = (D_001D9740 & 0xF800FFFFu) | ((unsigned int)D_00263C80[128] << 16);
    D_001D974C = func_1A8E00(
        ((unsigned int)D_00263C80[127] << 16) | 0x800060D9u, D_001D97C0, D_001DA0E8, 0);
    func_1B3578(&D_001D9744, D_001D973C, &D_001D9748, D_001D9740, 0);
    func_0E7358(7);
}
