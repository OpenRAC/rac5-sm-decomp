/* RAC5 role
 * Symbol: func_1C6540
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_001F8210 is -1 before the call. func_1D1120
 *   registers a pair, func_1C6490 and func_1C0A30 prepare two records and
 *   register a keyed effect, and func_1CEDB0 prepares one more key curve. The
 *   packed words combine a texture number from D_00283C80 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C6540; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C6540 */
extern int D_00283C80[];
extern int D_001F8210;
extern int D_001F820C;
extern int D_001F8214;
extern int D_001F8218;
extern int D_001F821C;
extern char D_001F82B0[];
extern char D_001F8290[];
extern char D_001F8350[];
extern char D_001F8370[];

extern void func_1D1120(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1C6490(unsigned int, char *, char *, void *);
extern void func_1C6760(void *head);
extern void func_1CEDB0(void *a);
extern int func_1C0A30(unsigned int id, void *a, void *b, int c);
extern int func_0E0DA8(unsigned int id);

void func_1C6540(void)
{
    if (D_001F8210 == -1) {
        func_1D1120(&D_001F8210, ((unsigned int)D_00283C80[124] << 16) | 0x580064D9u, &D_001F820C,
                    ((unsigned int)D_00283C80[126] << 16) | 0x580024D9u, 0);
        D_001F8214 = func_1C6490(
            ((unsigned int)D_00283C80[125] << 16) | 0x580064D9u, D_001F8350, D_001F82B0, func_1C6760);
        func_1CEDB0(D_001F8370);
        D_001F8218 = func_1C0A30(((unsigned int)D_00283C80[123] << 16) | 0x580034D9u, D_001F8290, D_001F82B0, 0);
        D_001F821C = func_0E0DA8(((unsigned int)D_00283C80[46] << 16) | 0x580074D9u);
    }
}
