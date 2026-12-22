/* RAC5 role
 * Symbol: func_1A8678
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1E5850 prepares and registers a keyed effect and returns
 *   its handle, func_1F26A0 registers two effects and stores both handles, and
 *   func_0F0548 fills the record of an index. The texture numbers come from
 *   D_002AD6C0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A8678; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1A8678 */
extern int D_002AD6C0[];
extern unsigned int D_0021D3B4;
extern unsigned int D_0021D3B8;
extern int D_0021D3BC;
extern int D_0021D3C0;
extern int D_0021D3C4;
extern char D_0021D438[];
extern char D_0021DF58[];

extern int func_1E5850(unsigned int, char *, char *, void *);
extern void func_1F26A0(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0F0548(int index);

void func_1A8678(void)
{
    D_0021D3B4 = (D_0021D3B4 & 0xF800FFFFu) | ((unsigned int)D_002AD6C0[90] << 16);
    D_0021D3B8 = (D_0021D3B8 & 0xF800FFFFu) | ((unsigned int)D_002AD6C0[128] << 16);
    D_0021D3C4 = func_1E5850(
        ((unsigned int)D_002AD6C0[127] << 16) | 0x800060D9u, D_0021D438, D_0021DF58, 0);
    func_1F26A0(&D_0021D3BC, D_0021D3B4, &D_0021D3C0, D_0021D3B8, 0);
    func_0F0548(7);
}
