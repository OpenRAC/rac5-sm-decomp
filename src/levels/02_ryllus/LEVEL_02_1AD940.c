/* RAC5 role
 * Symbol: func_1AD940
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
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AD940; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1AD940 */
extern int D_002AF2C0[];
extern unsigned int D_0021D894;
extern unsigned int D_0021D898;
extern int D_0021D89C;
extern int D_0021D8A0;
extern int D_0021D8A4;
extern char D_0021D918[];
extern char D_0021E1D0[];

extern int func_1EBD30(unsigned int, char *, char *, void *);
extern void func_1F69C0(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0F58F8(int index);

void func_1AD940(void)
{
    D_0021D894 = (D_0021D894 & 0xF800FFFFu) | ((unsigned int)D_002AF2C0[90] << 16);
    D_0021D898 = (D_0021D898 & 0xF800FFFFu) | ((unsigned int)D_002AF2C0[128] << 16);
    D_0021D8A4 = func_1EBD30(
        ((unsigned int)D_002AF2C0[127] << 16) | 0x800060D9u, D_0021D918, D_0021E1D0, 0);
    func_1F69C0(&D_0021D89C, D_0021D894, &D_0021D8A0, D_0021D898, 0);
    func_0F58F8(7);
}
