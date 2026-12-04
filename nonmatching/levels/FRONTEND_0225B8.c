/* USA FRONTEND.REL:0x0225B8, retained 296-byte C attempt (3 December 2026); no matching credit.
 * Pinned route: 280 bytes, 15/74 equal words. Retail passes the loaded mode
 * unchanged to the callees and reloads the record pointer in one branch; the
 * callees are declared without prototypes here only to keep the loaded value
 * in the first argument register.
 * Reopen with the callees' real prototypes and the original mode variable.
 */
extern void func_01E570(int a);
extern void func_022168(void *g);
extern void func_0221D8();
extern void func_0222B8();
extern void func_0223C0();
extern void func_0224B8();
extern char *D_0003285C;
extern int D_00032864;
extern unsigned D_00032868;

void func_0225B8(void)
{
    switch (*(unsigned *)(D_0003285C + 4)) {
    case 2:
        if (D_00032868 != 0xFFFFFFFFu) {
            func_01E570(D_00032868);
        }
        D_00032868 = 0xFFFFFFFFu;
        func_022168(D_0003285C);
        break;
    case 0:
        if (*(int *)(D_0003285C + 0xC) != 0) {
            *(int *)(D_0003285C + 4) = 1;
            D_00032864 = 1;
        }
        break;
    case 1:
        switch (D_00032864) {
        case 1:
            func_0221D8();
            break;
        case 2:
            func_0222B8();
            break;
        case 3:
            func_0223C0();
            break;
        case 4:
            func_0224B8();
            break;
        }
        break;
    }
}
