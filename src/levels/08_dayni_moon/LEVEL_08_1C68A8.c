/* RAC5 role
 * Symbol: func_1C68A8
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_2183F0 prepares and registers a keyed effect and returns
 *   its handle, func_2254D0 registers two effects and stores both handles, and
 *   func_0FB190 fills the record of an index. The texture numbers come from
 *   D_002E7040. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C68A8; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1C68A8 */
extern int D_002E7040[];
extern unsigned int D_00251ED4;
extern unsigned int D_00251ED8;
extern int D_00251EDC;
extern int D_00251EE0;
extern int D_00251EE4;
extern char D_00251F58[];
extern char D_00252D70[];

extern int func_2183F0(unsigned int, char *, char *, void *);
extern void func_2254D0(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0FB190(int index);

void func_1C68A8(void)
{
    D_00251ED4 = (D_00251ED4 & 0xF800FFFFu) | ((unsigned int)D_002E7040[90] << 16);
    D_00251ED8 = (D_00251ED8 & 0xF800FFFFu) | ((unsigned int)D_002E7040[128] << 16);
    D_00251EE4 = func_2183F0(
        ((unsigned int)D_002E7040[127] << 16) | 0x800060D9u, D_00251F58, D_00252D70, 0);
    func_2254D0(&D_00251EDC, D_00251ED4, &D_00251EE0, D_00251ED8, 0);
    func_0FB190(7);
}
