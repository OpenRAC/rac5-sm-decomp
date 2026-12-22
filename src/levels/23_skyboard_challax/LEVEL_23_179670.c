/* RAC5 role
 * Symbol: func_179670
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1A8A30 prepares and registers a keyed effect and returns
 *   its handle, func_1B31A8 registers two effects and stores both handles, and
 *   func_0E2630 fills the record of an index. The texture numbers come from
 *   D_00269200. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x179670; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x179670 */
extern int D_00269200[];
extern unsigned int D_001DBD24;
extern unsigned int D_001DBD28;
extern int D_001DBD2C;
extern int D_001DBD30;
extern int D_001DBD34;
extern char D_001DBDA8[];
extern char D_001DC500[];

extern int func_1A8A30(unsigned int, char *, char *, void *);
extern void func_1B31A8(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0E2630(int index);

void func_179670(void)
{
    D_001DBD24 = (D_001DBD24 & 0xF800FFFFu) | ((unsigned int)D_00269200[90] << 16);
    D_001DBD28 = (D_001DBD28 & 0xF800FFFFu) | ((unsigned int)D_00269200[128] << 16);
    D_001DBD34 = func_1A8A30(
        ((unsigned int)D_00269200[127] << 16) | 0x800060D9u, D_001DBDA8, D_001DC500, 0);
    func_1B31A8(&D_001DBD2C, D_001DBD24, &D_001DBD30, D_001DBD28, 0);
    func_0E2630(7);
}
