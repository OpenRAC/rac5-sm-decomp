typedef struct { int w_00; int w_04; int w_08; } Sm;
typedef struct { char *p; } Hold;

extern Sm D_0010B9D0;
extern int D_00027E30;
extern unsigned int D_00027E38;
extern int D_00027E3C;
extern unsigned char D_00027E50;
extern Hold D_00027E9C;

extern int func_01B3B0(int a);
extern int func_01B898(void);
extern int func_01B4B8(void);
extern int func_01C490(void);
extern int func_016988(void);
extern int func_020C40(int a);
extern int func_003590(void);
extern int func_003600(void);

void func_001C28(void)
{
    switch (D_0010B9D0.w_00) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 8:
    case 9:
    case 10:
        break;
    case 7:
        {
            int a;
            long flag; int t;
            a = D_00027E30;
            D_00027E38 = 0;
            D_00027E3C = 5;
            if (a == -1) {
                D_00027E30 = D_0010B9D0.w_08;
            }
            flag = 0;
            if (D_00027E30 != 0) {
                t = (D_00027E50 != 0); flag = t;
            }
            if (flag & 0xFF) {
                func_020C40(*(int *)(D_00027E9C.p + 0x1C6C));
            }
            func_003590();
            func_003600();
        }
        break;
    case 11:
        if (D_0010B9D0.w_08 == 0) {
            D_0010B9D0.w_08 = 3;
        }
        func_01B3B0(D_0010B9D0.w_08);
        break;
    case 12:
        func_01B898();
        break;
    case 13:
        func_01B4B8();
        break;
    case 15:
        func_016988();
        break;
    case 14:
        func_01C490();
        break;
    }
    D_0010B9D0.w_08 = 0;
}
