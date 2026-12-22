/* RAC5 role
 * Symbol: func_159BD8
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_17FDB8 prepares and registers a keyed effect and returns
 *   its handle, func_186898 registers two effects and stores both handles, and
 *   func_0D99D0 fills the record of an index. The texture numbers come from
 *   D_0023F540. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x159BD8; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x159BD8 */
extern int D_0023F540[];
extern unsigned int D_001B1404;
extern unsigned int D_001B1408;
extern int D_001B140C;
extern int D_001B1410;
extern int D_001B1414;
extern char D_001B1488[];
extern char D_001B1A58[];

extern int func_17FDB8(unsigned int, char *, char *, void *);
extern void func_186898(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0D99D0(int index);

void func_159BD8(void)
{
    D_001B1404 = (D_001B1404 & 0xF800FFFFu) | ((unsigned int)D_0023F540[90] << 16);
    D_001B1408 = (D_001B1408 & 0xF800FFFFu) | ((unsigned int)D_0023F540[128] << 16);
    D_001B1414 = func_17FDB8(
        ((unsigned int)D_0023F540[127] << 16) | 0x800060D9u, D_001B1488, D_001B1A58, 0);
    func_186898(&D_001B140C, D_001B1404, &D_001B1410, D_001B1408, 0);
    func_0D99D0(7);
}
