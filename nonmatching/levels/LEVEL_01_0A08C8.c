/* USA LEVEL_01.REL:0x0A08C8, 40 bytes.
 * Pinned GNU EE compiler and assembler with -fno-delayed-branch -fno-schedule-insns.
 * 40 linked bytes, 3 differing words from +0x10.
 * Keep the restored state word in the conditional branch's delay slot,
 * with separate return paths and the nonzero case returning one.
 */
typedef struct {
    int word;
    unsigned char flag;
} Block;

extern Block D_0029C8C0;

int func_0A08C8(int flag)
{
    int prior = D_0029C8C0.word;
    D_0029C8C0.flag = flag;
    D_0029C8C0.word = prior;
    if (flag)
        return 1;
}
