/* RAC5 role
 * Symbol: func_1EE130
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_00222B80 is -1 before the call. func_1F9EC8
 *   registers a pair, func_1EE080 and func_1E8620 prepare two records and
 *   register a keyed effect, and func_1F7B58 prepares one more key curve. The
 *   packed words combine a texture number from D_002B25C0 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1EE130; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1EE130 */
extern int D_002B25C0[];
extern int D_00222B80;
extern int D_00222B7C;
extern int D_00222B84;
extern int D_00222B88;
extern int D_00222B8C;
extern char D_00222C20[];
extern char D_00222C00[];
extern char D_00222CC0[];
extern char D_00222CE0[];

extern void func_1F9EC8(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_1EE080(unsigned int, char *, char *, void *);
extern void func_1EE350(void *head);
extern void func_1F7B58(void *a);
extern int func_1E8620(unsigned int id, void *a, void *b, int c);
extern int func_0E8A88(unsigned int id);

void func_1EE130(void)
{
    if (D_00222B80 == -1) {
        func_1F9EC8(&D_00222B80, ((unsigned int)D_002B25C0[124] << 16) | 0x580064D9u, &D_00222B7C,
                    ((unsigned int)D_002B25C0[126] << 16) | 0x580024D9u, 0);
        D_00222B84 = func_1EE080(
            ((unsigned int)D_002B25C0[125] << 16) | 0x580064D9u, D_00222CC0, D_00222C20, func_1EE350);
        func_1F7B58(D_00222CE0);
        D_00222B88 = func_1E8620(((unsigned int)D_002B25C0[123] << 16) | 0x580034D9u, D_00222C00, D_00222C20, 0);
        D_00222B8C = func_0E8A88(((unsigned int)D_002B25C0[46] << 16) | 0x580074D9u);
    }
}
