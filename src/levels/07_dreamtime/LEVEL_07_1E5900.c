/* RAC5 role
 * Symbol: func_1E5900
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_0021DF70 is -1 before the call. func_1F26A0
 *   registers a pair, func_1E5850 and func_1DE588 prepare two records and
 *   register a keyed effect, and func_1EE170 prepares one more key curve. The
 *   packed words combine a texture number from D_002AD6C0 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1E5900; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1E5900 */
extern int D_002AD6C0[];
extern int D_0021DF70;
extern int D_0021DF6C;
extern int D_0021DF74;
extern int D_0021DF78;
extern int D_0021DF7C;
extern char D_0021E010[];
extern char D_0021DFF0[];
extern char D_0021E0B0[];
extern char D_0021E0D0[];

extern void func_1F26A0(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1E5850(unsigned int, char *, char *, void *);
extern void func_1E5B20(void *head);
extern void func_1EE170(void *a);
extern int func_1DE588(unsigned int id, void *a, void *b, int c);
extern int func_0E4860(unsigned int id);

void func_1E5900(void)
{
    if (D_0021DF70 == -1) {
        func_1F26A0(&D_0021DF70, ((unsigned int)D_002AD6C0[124] << 16) | 0x580064D9u, &D_0021DF6C,
                    ((unsigned int)D_002AD6C0[126] << 16) | 0x580024D9u, 0);
        D_0021DF74 = func_1E5850(
            ((unsigned int)D_002AD6C0[125] << 16) | 0x580064D9u, D_0021E0B0, D_0021E010, func_1E5B20);
        func_1EE170(D_0021E0D0);
        D_0021DF78 = func_1DE588(((unsigned int)D_002AD6C0[123] << 16) | 0x580034D9u, D_0021DFF0, D_0021E010, 0);
        D_0021DF7C = func_0E4860(((unsigned int)D_002AD6C0[46] << 16) | 0x580074D9u);
    }
}
