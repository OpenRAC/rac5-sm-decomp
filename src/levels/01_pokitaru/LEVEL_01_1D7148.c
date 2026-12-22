/* RAC5 role
 * Symbol: func_1D7148
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_00209298 is -1 before the call. func_1E1D28
 *   registers a pair, func_1D7098 and func_1D1638 prepare two records and
 *   register a keyed effect, and func_1DF9B8 prepares one more key curve. The
 *   packed words combine a texture number from D_00297DC0 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1D7148; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1D7148 */
extern int D_00297DC0[];
extern int D_00209298;
extern int D_00209294;
extern int D_0020929C;
extern int D_002092A0;
extern int D_002092A4;
extern char D_00209338[];
extern char D_00209318[];
extern char D_002093D8[];
extern char D_002093F8[];

extern void func_1E1D28(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1D7098(unsigned int, char *, char *, void *);
extern void func_1D7368(void *head);
extern void func_1DF9B8(void *a);
extern int func_1D1638(unsigned int id, void *a, void *b, int c);
extern int func_0E31C8(unsigned int id);

void func_1D7148(void)
{
    if (D_00209298 == -1) {
        func_1E1D28(&D_00209298, ((unsigned int)D_00297DC0[124] << 16) | 0x580064D9u, &D_00209294,
                    ((unsigned int)D_00297DC0[126] << 16) | 0x580024D9u, 0);
        D_0020929C = func_1D7098(
            ((unsigned int)D_00297DC0[125] << 16) | 0x580064D9u, D_002093D8, D_00209338, func_1D7368);
        func_1DF9B8(D_002093F8);
        D_002092A0 = func_1D1638(((unsigned int)D_00297DC0[123] << 16) | 0x580034D9u, D_00209318, D_00209338, 0);
        D_002092A4 = func_0E31C8(((unsigned int)D_00297DC0[46] << 16) | 0x580074D9u);
    }
}
