/* RAC5 role
 * Symbol: func_1AA3E0
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1E9098 prepares and registers a keyed effect and returns
 *   its handle, func_1F8CB8 registers two effects and stores both handles, and
 *   func_0EDFE0 fills the record of an index. The texture numbers come from
 *   D_002B2C40. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1AA3E0; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1AA3E0 */
extern int D_002B2C40[];
extern unsigned int D_00221804;
extern unsigned int D_00221808;
extern int D_0022180C;
extern int D_00221810;
extern int D_00221814;
extern char D_00221888[];
extern char D_00222148[];

extern int func_1E9098(unsigned int, char *, char *, void *);
extern void func_1F8CB8(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0EDFE0(int index);

void func_1AA3E0(void)
{
    D_00221804 = (D_00221804 & 0xF800FFFFu) | ((unsigned int)D_002B2C40[90] << 16);
    D_00221808 = (D_00221808 & 0xF800FFFFu) | ((unsigned int)D_002B2C40[128] << 16);
    D_00221814 = func_1E9098(
        ((unsigned int)D_002B2C40[127] << 16) | 0x800060D9u, D_00221888, D_00222148, 0);
    func_1F8CB8(&D_0022180C, D_00221804, &D_00221810, D_00221808, 0);
    func_0EDFE0(7);
}
