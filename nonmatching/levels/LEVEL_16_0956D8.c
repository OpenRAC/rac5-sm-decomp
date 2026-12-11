/* USA LEVEL_16:0956D8, 452-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 452
 * bytes, 113 of 113 words. No matching credit.
 * Remaining issue: the cell type helper returns zero on both paths so that
 * GCC keeps the bound test and the type comparisons retail performs on a
 * constant zero. That is a form chosen for code generation, like the dead
 * statement refused for blocker 10, so it is not offered as accepted C.
 * Reopen with evidence of the real type lookup (a stubbed table or a
 * callee) that leaves the same comparisons.
 */
extern int D_001A48B0;

extern long long func_095930(void);
extern int func_022890(unsigned int row, int column);
extern int func_024EA8(int a, int b);
extern int func_0961C8(unsigned short x, unsigned short y);
extern void func_096128(unsigned short x, unsigned short y, int val, int mode);

static __inline__ int GetCellType(unsigned short x, unsigned short y)
{
    if (x > 0x200 || y > 0x200)
        return 0;
    return 0;
}

int func_0956D8(void)
{
    unsigned short x;
    unsigned short y;
    int flag;
    int extra;

    if (!func_095930())
        return 0;
    extra = func_022890(0x17, -1);
    flag = 0;
    if (func_024EA8(0x9C, 0xFF) || extra)
        flag = 1;
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            int bit = func_0961C8(x, y) & 0xFF;
            int type = GetCellType(x, y);

            if (D_001A48B0 == 4) {
                int changed = 0;

                if (flag) {
                    switch (type) {
                    case 4:
                        type = 2;
                        changed = 1;
                        break;
                    case 9:
                        changed = 1;
                        type = 3;
                        break;
                    }
                }
                if (changed) {
                    func_096128(x, y, type, 1);
                    continue;
                }
            }
            if (bit) {
                if (type == 5)
                    type = 0xE;
                func_096128(x, y, type, 1);
            } else if (extra) {
                if (type == 5)
                    func_096128(x, y, 5, 1);
            } else if (D_001A48B0 == 4 && flag && type == 5) {
                func_096128(x, y, 0xD, 1);
            }
        }
    }
    return 1;
}
