/* USA LEVEL_08.REL:0x20F4B8, retained 344-byte C attempt (3 December 2026); no matching credit.
 * Pinned route: 344 bytes, 80/86 equal words. Only the block after the second
 * allocation differs: retail stores the result before the multiplication and
 * loads the list head after it.
 * Reopen with the original declaration of the pool record.
 */
extern int D_003EB468[];
extern int D_003EB46C;
extern int D_003EB470;
extern int D_003EB474;
extern int D_00279370[];
extern int func_11FF40(int, int, int *, int);
extern int func_11FE90(int, int, int, int *, int);
extern void func_20F468(int);

void func_20F4B8(int a0, int a1)
{
    int p;
    int end;
    int first;
    int s2;
    int n;
    int q;
    int qe;
    int *head;
    int *p474;

    D_003EB470 = a0;
    D_003EB46C = func_11FF40(a0 * 0x2330, 0, D_00279370, 0x37);
    p474 = &D_003EB474;
    *p474 = func_11FF40(a0 * 0xC, 0, D_00279370, 0x38);

    head = D_003EB468;
    n = D_003EB470;
    end = n * 0x2330 + D_003EB46C;
    first = D_003EB46C;
    end = end - 0x2330;
    if (first != end) {
        p = first;
        do {
            *(int *)p = p + 0x2330;
            p = p + 0x2330;
        } while (p != end);
    }
    *(int *)(first + n * 0x2330 - 0x2330) = 0;
    *head = first;
    s2 = func_11FE90(0x40, (a0 * a1) << 6, 0, D_00279370, 0x3D);

    end = D_003EB46C;
    qe = end + a0 * 0x2330;
    if (end != qe) {
        do {
            func_20F468(end + 0x10);
            *(int *)(end + 0xC8) = s2;
            *(int *)(end + 0xD4) = 0;
            end = end + 0x2330;
            s2 = s2 + (a1 << 6);
        } while (end != qe);
    }
}
