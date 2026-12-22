/* RAC5 role
 * Symbol: func_18DE98
 * Name: SetupMutantCowEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Inserts two texture numbers from the resource table into two
 *   packed words, registers one keyed effect and one effect pair, stores their
 *   handles, and prepares the effect setup of index 7.
 * Evidence: func_1C48E0 prepares and registers a keyed effect and returns
 *   its handle, func_1CF570 registers two effects and stores both handles, and
 *   func_0E8808 fills the record of an index. The texture numbers come from
 *   D_00284B40. The class table names these functions as the level setup of
 *   the classes MutantCow and MutantMadCow.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x18DE98; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x18DE98 */
extern int D_00284B40[];
extern unsigned int D_001F7904;
extern unsigned int D_001F7908;
extern int D_001F790C;
extern int D_001F7910;
extern int D_001F7914;
extern char D_001F7988[];
extern char D_001F8138[];

extern int func_1C48E0(unsigned int, char *, char *, void *);
extern void func_1CF570(int *out1, unsigned int flags, int *out2, int a, int b);
extern void func_0E8808(int index);

void func_18DE98(void)
{
    D_001F7904 = (D_001F7904 & 0xF800FFFFu) | ((unsigned int)D_00284B40[90] << 16);
    D_001F7908 = (D_001F7908 & 0xF800FFFFu) | ((unsigned int)D_00284B40[128] << 16);
    D_001F7914 = func_1C48E0(
        ((unsigned int)D_00284B40[127] << 16) | 0x800060D9u, D_001F7988, D_001F8138, 0);
    func_1CF570(&D_001F790C, D_001F7904, &D_001F7910, D_001F7908, 0);
    func_0E8808(7);
}
