/* RAC5 role
 * Symbol: func_163760
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_18C770 prepares and registers a keyed effect and returns
 *   its handle, func_193250 registers two effects and stores both handles, and
 *   func_0DAAA8 fills the record of an index. The texture numbers come from
 *   D_0024E240. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x163760; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x163760 */
extern int D_0024E240[];
extern unsigned int D_001BDEFC;
extern unsigned int D_001BDF00;
extern int D_001BDF04;
extern int D_001BDF08;
extern int D_001BDF0C;
extern char D_001BDF80[];
extern char D_001BE580[];

extern int func_18C770(unsigned int, char *, char *, void *);
extern void func_193250(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0DAAA8(int index);

void func_163760(void)
{
    D_001BDEFC = (D_001BDEFC & 0xF800FFFFu) | ((unsigned int)D_0024E240[90] << 16);
    D_001BDF00 = (D_001BDF00 & 0xF800FFFFu) | ((unsigned int)D_0024E240[128] << 16);
    D_001BDF0C = func_18C770(
        ((unsigned int)D_0024E240[127] << 16) | 0x800060D9u, D_001BDF80, D_001BE580, 0);
    func_193250(&D_001BDF04, D_001BDEFC, &D_001BDF08, D_001BDF00, 0);
    func_0DAAA8(7);
}
