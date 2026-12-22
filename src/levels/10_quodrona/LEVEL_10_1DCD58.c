/* RAC5 role
 * Symbol: func_1DCD58
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_00212210 is -1 before the call. func_1E9680
 *   registers a pair, func_1DCCA8 and func_1D59E0 prepare two records and
 *   register a keyed effect, and func_1E7310 prepares one more key curve. The
 *   packed words combine a texture number from D_002A11C0 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1DCD58; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1DCD58 */
extern int D_002A11C0[];
extern int D_00212210;
extern int D_0021220C;
extern int D_00212214;
extern int D_00212218;
extern int D_0021221C;
extern char D_002122B0[];
extern char D_00212290[];
extern char D_00212350[];
extern char D_00212370[];

extern void func_1E9680(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1DCCA8(unsigned int, char *, char *, void *);
extern void func_1DCF78(void *head);
extern void func_1E7310(void *a);
extern int func_1D59E0(unsigned int id, void *a, void *b, int c);
extern int func_0E4608(unsigned int id);

void func_1DCD58(void)
{
    if (D_00212210 == -1) {
        func_1E9680(&D_00212210, ((unsigned int)D_002A11C0[124] << 16) | 0x580064D9u, &D_0021220C,
                    ((unsigned int)D_002A11C0[126] << 16) | 0x580024D9u, 0);
        D_00212214 = func_1DCCA8(
            ((unsigned int)D_002A11C0[125] << 16) | 0x580064D9u, D_00212350, D_002122B0, func_1DCF78);
        func_1E7310(D_00212370);
        D_00212218 = func_1D59E0(((unsigned int)D_002A11C0[123] << 16) | 0x580034D9u, D_00212290, D_002122B0, 0);
        D_0021221C = func_0E4608(((unsigned int)D_002A11C0[46] << 16) | 0x580074D9u);
    }
}
