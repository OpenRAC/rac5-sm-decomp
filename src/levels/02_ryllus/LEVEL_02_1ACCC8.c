/* RAC5 role
 * Symbol: func_1ACCC8
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1EBD30 prepares and registers a keyed effect and returns
 *   its handle, func_1F69C0 registers two effects and stores both handles, and
 *   func_0F58F8 fills the record of an index. The texture numbers come from
 *   D_002AF2C0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1ACCC8; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1ACCC8 */
extern int D_002AF2C0[];
extern unsigned int D_0021D7EC;
extern unsigned int D_0021D7F0;
extern int D_0021D7F4;
extern int D_0021D7F8;
extern int D_0021D7FC;
extern char D_0021D870[];
extern char D_0021E1D0[];

extern int func_1EBD30(unsigned int, char *, char *, void *);
extern void func_1F69C0(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0F58F8(int index);

void func_1ACCC8(void)
{
    D_0021D7EC = (D_0021D7EC & 0xF800FFFFu) | ((unsigned int)D_002AF2C0[90] << 16);
    D_0021D7F0 = (D_0021D7F0 & 0xF800FFFFu) | ((unsigned int)D_002AF2C0[128] << 16);
    D_0021D7FC = func_1EBD30(
        ((unsigned int)D_002AF2C0[127] << 16) | 0x800060D9u, D_0021D870, D_0021E1D0, 0);
    func_1F69C0(&D_0021D7F4, D_0021D7EC, &D_0021D7F8, D_0021D7F0, 0);
    func_0F58F8(7);
}
