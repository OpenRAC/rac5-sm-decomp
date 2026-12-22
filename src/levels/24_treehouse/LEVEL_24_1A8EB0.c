/* RAC5 role
 * Symbol: func_1A8EB0
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_001DA100 is -1 before the call. func_1B3578
 *   registers a pair, func_1A8E00 and func_1A1B38 prepare two records and
 *   register a keyed effect, and func_1B1208 prepares one more key curve. The
 *   packed words combine a texture number from D_00263C80 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1A8EB0; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1A8EB0 */
extern int D_00263C80[];
extern int D_001DA100;
extern int D_001DA0FC;
extern int D_001DA104;
extern int D_001DA108;
extern int D_001DA10C;
extern char D_001DA1A0[];
extern char D_001DA180[];
extern char D_001DA240[];
extern char D_001DA260[];

extern void func_1B3578(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1A8E00(unsigned int, char *, char *, void *);
extern void func_1A90D0(void *head);
extern void func_1B1208(void *a);
extern int func_1A1B38(unsigned int id, void *a, void *b, int c);
extern int func_0DA688(unsigned int id);

void func_1A8EB0(void)
{
    if (D_001DA100 == -1) {
        func_1B3578(&D_001DA100, ((unsigned int)D_00263C80[124] << 16) | 0x580064D9u, &D_001DA0FC,
                    ((unsigned int)D_00263C80[126] << 16) | 0x580024D9u, 0);
        D_001DA104 = func_1A8E00(
            ((unsigned int)D_00263C80[125] << 16) | 0x580064D9u, D_001DA240, D_001DA1A0, func_1A90D0);
        func_1B1208(D_001DA260);
        D_001DA108 = func_1A1B38(((unsigned int)D_00263C80[123] << 16) | 0x580034D9u, D_001DA180, D_001DA1A0, 0);
        D_001DA10C = func_0DA688(((unsigned int)D_00263C80[46] << 16) | 0x580074D9u);
    }
}
