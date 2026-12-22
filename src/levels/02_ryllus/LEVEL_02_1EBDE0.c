/* RAC5 role
 * Symbol: func_1EBDE0
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_0021E1E8 is -1 before the call. func_1F69C0
 *   registers a pair, func_1EBD30 and func_1E62D0 prepare two records and
 *   register a keyed effect, and func_1F4650 prepares one more key curve. The
 *   packed words combine a texture number from D_002AF2C0 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1EBDE0; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1EBDE0 */
extern int D_002AF2C0[];
extern int D_0021E1E8;
extern int D_0021E1E4;
extern int D_0021E1EC;
extern int D_0021E1F0;
extern int D_0021E1F4;
extern char D_0021E288[];
extern char D_0021E268[];
extern char D_0021E328[];
extern char D_0021E348[];

extern void func_1F69C0(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1EBD30(unsigned int, char *, char *, void *);
extern void func_1EC000(void *head);
extern void func_1F4650(void *a);
extern int func_1E62D0(unsigned int id, void *a, void *b, int c);
extern int func_0E9B58(unsigned int id);

void func_1EBDE0(void)
{
    if (D_0021E1E8 == -1) {
        func_1F69C0(&D_0021E1E8, ((unsigned int)D_002AF2C0[124] << 16) | 0x580064D9u, &D_0021E1E4,
                    ((unsigned int)D_002AF2C0[126] << 16) | 0x580024D9u, 0);
        D_0021E1EC = func_1EBD30(
            ((unsigned int)D_002AF2C0[125] << 16) | 0x580064D9u, D_0021E328, D_0021E288, func_1EC000);
        func_1F4650(D_0021E348);
        D_0021E1F0 = func_1E62D0(((unsigned int)D_002AF2C0[123] << 16) | 0x580034D9u, D_0021E268, D_0021E288, 0);
        D_0021E1F4 = func_0E9B58(((unsigned int)D_002AF2C0[46] << 16) | 0x580074D9u);
    }
}
