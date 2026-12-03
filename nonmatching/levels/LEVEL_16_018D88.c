/* USA LEVEL_16.REL:0x018D88, retained 296-byte C attempt (3 December 2026); no matching credit.
 * Pinned route with its switch table: 296 bytes, 70/74 equal words. Only the
 * two address bases loaded for the func_0263F0 arguments are in swapped
 * registers.
 * Reopen with the original types of D_001E00A8 and D_001A1AB4.
 */
typedef struct { int w_00; int w_04; int w_08; } Sm;
typedef struct { unsigned char pad[0x174]; int w_174; } Pool;
typedef struct { char *p; } Hold;

extern Sm D_001DE8E8;
extern int D_0019AE80;
extern unsigned int D_0019AE88;
extern int D_0019AE8C;
extern int D_0019AE9C;
extern unsigned char D_0019AEA4;
extern Hold D_001A1AB4;
extern Pool *D_001E00A8;

extern int func_0AA628(void);
extern int func_0AA6B0(int a);
extern int func_019420(void);
extern int func_029B90(int a);
extern int func_10FC18(int a);
extern int func_025C20(void);
extern int func_0263F0(int a, char *b);
extern int func_025988(void);
extern int func_0259F8(void);

void func_018D88(void)
{
    switch (D_001DE8E8.w_00) {
    case 1:
        func_0AA628();
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        func_029B90(D_0019AE9C);
        func_019420();
        break;
    case 6:
        func_0AA6B0(D_001DE8E8.w_08);
        break;
    case 8:
    case 9:
    case 10:
        break;
    case 7:
        func_10FC18(0);
        {
            int a;
            long flag; int t;
            a = D_0019AE80;
            D_0019AE88 = 0;
            D_0019AE8C = 5;
            if (a == -1) {
                D_0019AE80 = D_001DE8E8.w_08;
            }
            flag = 0;
            if (D_0019AE80 != 0) {
                t = (D_0019AEA4 != 0); flag = t;
            }
            if (flag & 0xFF) {
                func_025C20();
                func_0263F0(D_001E00A8->w_174, D_001A1AB4.p);
            }
            func_025988();
            func_0259F8();
        }
        break;
    }
    D_001DE8E8.w_08 = 0;
}
