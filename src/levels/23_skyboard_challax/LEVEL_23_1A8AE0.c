/* RAC5 role
 * Symbol: func_1A8AE0
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_001DC518 is -1 before the call. func_1B31A8
 *   registers a pair, func_1A8A30 and func_1A2FD0 prepare two records and
 *   register a keyed effect, and func_1B0E38 prepares one more key curve. The
 *   packed words combine a texture number from D_00269200 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1A8AE0; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1A8AE0 */
extern int D_00269200[];
extern int D_001DC518;
extern int D_001DC514;
extern int D_001DC51C;
extern int D_001DC520;
extern int D_001DC524;
extern char D_001DC5B8[];
extern char D_001DC598[];
extern char D_001DC658[];
extern char D_001DC678[];

extern void func_1B31A8(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1A8A30(unsigned int, char *, char *, void *);
extern void func_1A8D00(void *head);
extern void func_1B0E38(void *a);
extern int func_1A2FD0(unsigned int id, void *a, void *b, int c);
extern int func_0D7B50(unsigned int id);

void func_1A8AE0(void)
{
    if (D_001DC518 == -1) {
        func_1B31A8(&D_001DC518, ((unsigned int)D_00269200[124] << 16) | 0x580064D9u, &D_001DC514,
                    ((unsigned int)D_00269200[126] << 16) | 0x580024D9u, 0);
        D_001DC51C = func_1A8A30(
            ((unsigned int)D_00269200[125] << 16) | 0x580064D9u, D_001DC658, D_001DC5B8, func_1A8D00);
        func_1B0E38(D_001DC678);
        D_001DC520 = func_1A2FD0(((unsigned int)D_00269200[123] << 16) | 0x580034D9u, D_001DC598, D_001DC5B8, 0);
        D_001DC524 = func_0D7B50(((unsigned int)D_00269200[46] << 16) | 0x580074D9u);
    }
}
