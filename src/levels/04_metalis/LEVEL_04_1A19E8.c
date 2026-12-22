/* RAC5 role
 * Symbol: func_1A19E8
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1EE080 prepares and registers a keyed effect and returns
 *   its handle, func_1F9EC8 registers two effects and stores both handles, and
 *   func_0F6C80 fills the record of an index. The texture numbers come from
 *   D_002B25C0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A19E8; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A19E8 */
extern int D_002B25C0[];
extern unsigned int D_00221E94;
extern unsigned int D_00221E98;
extern int D_00221E9C;
extern int D_00221EA0;
extern int D_00221EA4;
extern char D_00221F18[];
extern char D_00222B68[];

extern int func_1EE080(unsigned int, char *, char *, void *);
extern void func_1F9EC8(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0F6C80(int index);

void func_1A19E8(void)
{
    D_00221E94 = (D_00221E94 & 0xF800FFFFu) | ((unsigned int)D_002B25C0[90] << 16);
    D_00221E98 = (D_00221E98 & 0xF800FFFFu) | ((unsigned int)D_002B25C0[128] << 16);
    D_00221EA4 = func_1EE080(
        ((unsigned int)D_002B25C0[127] << 16) | 0x800060D9u, D_00221F18, D_00222B68, 0);
    func_1F9EC8(&D_00221E9C, D_00221E94, &D_00221EA0, D_00221E98, 0);
    func_0F6C80(7);
}
