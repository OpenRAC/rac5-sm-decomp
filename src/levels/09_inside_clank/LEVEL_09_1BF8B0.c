/* RAC5 role
 * Symbol: func_1BF8B0
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_001F2F18 is -1 before the call. func_1CA490
 *   registers a pair, func_1BF800 and func_1B8538 prepare two records and
 *   register a keyed effect, and func_1C8120 prepares one more key curve. The
 *   packed words combine a texture number from D_0027F540 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1BF8B0; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1BF8B0 */
extern int D_0027F540[];
extern int D_001F2F18;
extern int D_001F2F14;
extern int D_001F2F1C;
extern int D_001F2F20;
extern int D_001F2F24;
extern char D_001F2FB8[];
extern char D_001F2F98[];
extern char D_001F3058[];
extern char D_001F3078[];

extern void func_1CA490(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1BF800(unsigned int, char *, char *, void *);
extern void func_1BFAD0(void *head);
extern void func_1C8120(void *a);
extern int func_1B8538(unsigned int id, void *a, void *b, int c);
extern int func_0DFD20(unsigned int id);

void func_1BF8B0(void)
{
    if (D_001F2F18 == -1) {
        func_1CA490(&D_001F2F18, ((unsigned int)D_0027F540[124] << 16) | 0x580064D9u, &D_001F2F14,
                    ((unsigned int)D_0027F540[126] << 16) | 0x580024D9u, 0);
        D_001F2F1C = func_1BF800(
            ((unsigned int)D_0027F540[125] << 16) | 0x580064D9u, D_001F3058, D_001F2FB8, func_1BFAD0);
        func_1C8120(D_001F3078);
        D_001F2F20 = func_1B8538(((unsigned int)D_0027F540[123] << 16) | 0x580034D9u, D_001F2F98, D_001F2FB8, 0);
        D_001F2F24 = func_0DFD20(((unsigned int)D_0027F540[46] << 16) | 0x580074D9u);
    }
}
