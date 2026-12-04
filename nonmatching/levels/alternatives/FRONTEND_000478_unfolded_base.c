/* USA FRONTEND.REL:0x000478, retained 88-byte C attempt (2 December 2026); no matching credit.
 * Pinned route: 3 differing words, first at +0x3C. Combine folds the record
 * base plus 0x10 into the argument load; retail keeps the base addition and
 * loads the field in the call's delay slot.
 * Reopen with evidence of the record type or of the call argument that keeps
 * the base address separate.
 */
extern void func_001808(void);
extern void func_002888(int);
extern unsigned char D_00027D60;
extern unsigned char D_00027D61;
extern unsigned char D_00027D74;
extern int D_0010A7C0[];

void func_000478(void) {
    unsigned char flag = D_00027D61;
    D_00027D60 = 0;
    if (flag) {
        func_001808();
        D_00027D61 = 0;
        if (D_00027D74) {
            do { func_002888(D_0010A7C0[4]); } while (0);
        }
    }
}
