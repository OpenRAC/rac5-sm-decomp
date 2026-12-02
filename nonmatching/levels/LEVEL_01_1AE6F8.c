/* USA LEVEL_01.REL:0x1AE6F8, 144 bytes. The pinned link reproduces this
 * placement. The other placements first differ at +0x14. Reopen after
 * reconciling the three wrappers' integer returns, the result globals'
 * declarations, and the placement-local bindings for the calls and data.
 */
typedef struct {
    unsigned char pad_00[0x34];
    unsigned int key;
} ResourceSet;

extern ResourceSet D_00297DC0;
extern int D_00208D38;
extern int D_00208D3C;
extern int D_00208D34;

extern int func_1E9FB0(unsigned int, unsigned int, unsigned int, unsigned int,
                       unsigned int, unsigned int);
extern int func_1AFBB8(int, int, int, int, int, int);
extern int func_1AF2E8(unsigned int, unsigned int, unsigned int, unsigned int,
                       unsigned int, unsigned int);

void func_1AE6F8(void)
{
    D_00208D38 = func_1E9FB0(11, D_00297DC0.key, 0, 0, 1, 1);
    D_00208D3C = func_1AFBB8(11, D_00297DC0.key, 0, 0, 1, 1);
    D_00208D34 = func_1AF2E8(11, D_00297DC0.key, 0, 0, 1, 1);
}
