/* RAC5 role
 * Symbol: func_13DEE0
 * Name: RegisterSharedEffects
 * Kind: inferred
 * Subsystem: Effects / Registration
 * Confidence: medium
 * Behavior: Registers a set of effects on the first call and stores their
 *   handles: one pair, two keyed effects and one more effect from the resource
 *   table. Does nothing when the first handle is already set.
 * Evidence: The first handle D_00166B98 is -1 before the call. func_143A58
 *   registers a pair, func_13DE30 and func_13CC28 prepare two records and
 *   register a keyed effect, and func_1416E8 prepares one more key curve. The
 *   packed words combine a texture number from D_001ED980 with fixed bits. The
 *   effects are not named.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x13DEE0; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x13DEE0 */
extern int D_001ED980[];
extern int D_00166B98;
extern int D_00166B94;
extern int D_00166B9C;
extern int D_00166BA0;
extern int D_00166BA4;
extern char D_00166C38[];
extern char D_00166C18[];
extern char D_00166CD8[];
extern char D_00166CF8[];

extern void func_143A58(int *out1, unsigned int flags, int *out2, int a, int b);
extern int func_13DE30(unsigned int, char *, char *, void *);
extern void func_13E100(void *head);
extern void func_1416E8(void *a);
extern int func_13CC28(unsigned int id, void *a, void *b, int c);
extern int func_0CED38(unsigned int id);

void func_13DEE0(void)
{
    if (D_00166B98 == -1) {
        func_143A58(&D_00166B98, ((unsigned int)D_001ED980[124] << 16) | 0x580064D9u, &D_00166B94,
                    ((unsigned int)D_001ED980[126] << 16) | 0x580024D9u, 0);
        D_00166B9C = func_13DE30(
            ((unsigned int)D_001ED980[125] << 16) | 0x580064D9u, D_00166CD8, D_00166C38, func_13E100);
        func_1416E8(D_00166CF8);
        D_00166BA0 = func_13CC28(((unsigned int)D_001ED980[123] << 16) | 0x580034D9u, D_00166C18, D_00166C38, 0);
        D_00166BA4 = func_0CED38(((unsigned int)D_001ED980[46] << 16) | 0x580074D9u);
    }
}
