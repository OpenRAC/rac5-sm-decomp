/* RAC5 role
 * Symbol: func_162158
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_189508 prepares and registers a keyed effect and returns
 *   its handle, func_193568 registers two effects and stores both handles, and
 *   func_0D9168 fills the record of an index. The texture numbers come from
 *   D_0024E3C0. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x162158; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x162158 */
extern int D_0024E3C0[];
extern unsigned int D_001BF0B4;
extern unsigned int D_001BF0B8;
extern int D_001BF0BC;
extern int D_001BF0C0;
extern int D_001BF0C4;
extern char D_001BF138[];
extern char D_001BF788[];

extern int func_189508(unsigned int, char *, char *, void *);
extern void func_193568(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0D9168(int index);

void func_162158(void)
{
    D_001BF0B4 = (D_001BF0B4 & 0xF800FFFFu) | ((unsigned int)D_0024E3C0[90] << 16);
    D_001BF0B8 = (D_001BF0B8 & 0xF800FFFFu) | ((unsigned int)D_0024E3C0[128] << 16);
    D_001BF0C4 = func_189508(
        ((unsigned int)D_0024E3C0[127] << 16) | 0x800060D9u, D_001BF138, D_001BF788, 0);
    func_193568(&D_001BF0BC, D_001BF0B4, &D_001BF0C0, D_001BF0B8, 0);
    func_0D9168(7);
}
