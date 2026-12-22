/* RAC5 role
 * Symbol: func_2184A0
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_00252D88 is -1 before the call. func_2254D0
 *   registers a pair, func_2183F0 and func_211128 prepare two records and
 *   register a keyed effect, and func_223160 prepares one more key curve. The
 *   packed words combine a texture number from D_002E7040 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2184A0; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2184A0 */
extern int D_002E7040[];
extern int D_00252D88;
extern int D_00252D84;
extern int D_00252D8C;
extern int D_00252D90;
extern int D_00252D94;
extern char D_00252E28[];
extern char D_00252E08[];
extern char D_00252EC8[];
extern char D_00252EE8[];

extern void func_2254D0(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_2183F0(unsigned int, char *, char *, void *);
extern void func_2186C0(void *head);
extern void func_223160(void *a);
extern int func_211128(unsigned int id, void *a, void *b, int c);
extern int func_0EE198(unsigned int id);

void func_2184A0(void)
{
    if (D_00252D88 == -1) {
        func_2254D0(&D_00252D88, ((unsigned int)D_002E7040[124] << 16) | 0x580064D9u, &D_00252D84,
                    ((unsigned int)D_002E7040[126] << 16) | 0x580024D9u, 0);
        D_00252D8C = func_2183F0(
            ((unsigned int)D_002E7040[125] << 16) | 0x580064D9u, D_00252EC8, D_00252E28, func_2186C0);
        func_223160(D_00252EE8);
        D_00252D90 = func_211128(((unsigned int)D_002E7040[123] << 16) | 0x580034D9u, D_00252E08, D_00252E28, 0);
        D_00252D94 = func_0EE198(((unsigned int)D_002E7040[46] << 16) | 0x580074D9u);
    }
}
