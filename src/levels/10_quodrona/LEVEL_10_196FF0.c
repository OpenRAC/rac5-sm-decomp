/* RAC5 role
 * Symbol: func_196FF0
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1DCCA8 prepares and registers a keyed effect and returns
 *   its handle, func_1E9680 registers two effects and stores both handles, and
 *   func_0EF088 fills the record of an index. The texture numbers come from
 *   D_002A11C0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x196FF0; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x196FF0 */
extern int D_002A11C0[];
extern unsigned int D_0021167C;
extern unsigned int D_00211680;
extern int D_00211684;
extern int D_00211688;
extern int D_0021168C;
extern char D_00211700[];
extern char D_002121F8[];

extern int func_1DCCA8(unsigned int, char *, char *, void *);
extern void func_1E9680(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0EF088(int index);

void func_196FF0(void)
{
    D_0021167C = (D_0021167C & 0xF800FFFFu) | ((unsigned int)D_002A11C0[90] << 16);
    D_00211680 = (D_00211680 & 0xF800FFFFu) | ((unsigned int)D_002A11C0[128] << 16);
    D_0021168C = func_1DCCA8(
        ((unsigned int)D_002A11C0[127] << 16) | 0x800060D9u, D_00211700, D_002121F8, 0);
    func_1E9680(&D_00211684, D_0021167C, &D_00211688, D_00211680, 0);
    func_0EF088(7);
}
