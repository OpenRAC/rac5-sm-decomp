/* USA LEVEL_01.REL at 0x171A60. Retained C candidate.
 * Pinned link: 316 of 296 bytes, 75 differing words, first at +0x0.
 * Reopen when this check is possible. Confirm the forwarded parameter types and lifetimes across the two draw calls.
 */
extern char D_00217E78[];
extern int D_0020788C;
extern int D_00207890;
extern void func_0E4C48(int mode, void *owner, void *data, unsigned int color,
                        float size, float f1, float width, float height,
                        float offset, float f5, float f6, int count, int style,
                        float f7, int enabled, int flags, int p8, void *p9);

void func_171A60(void *owner)
{
    func_0E4C48(1, owner, D_00217E78, 0xCC05E775U,
                 0.15f, 0.0f, 7.000139713287353515625f, 5.000099658966064453125f,
                 0.2000000178813934326171875f, 0.0f, 0.0f,
                 3, D_0020788C, 0.0f, 1, 0, 0, (void *)-1);
    func_0E4C48(0, owner, D_00217E78, 0xCC05E7CFU,
                 0.075f, 0.0f, 7.000139713287353515625f, 5.000099658966064453125f,
                 -0.2000000178813934326171875f, 0.0f, 0.0f,
                 1, D_00207890, 0.0f, 1, 0, 0, (void *)-1);
}
