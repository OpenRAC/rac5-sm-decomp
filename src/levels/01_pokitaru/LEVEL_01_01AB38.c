extern int D_0022FBE8;
extern int D_0021A7F0;
extern unsigned char D_00000000;
extern void func_0CA018(int a);
extern void func_0BB818(void);

void func_01AB38(void)
{
    switch (D_0022FBE8) {
    case 1:
        func_0CA018(0x14);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        func_0BB818();
        break;
    case 5:
        if (D_0021A7F0 == 5) {
            D_00000000 = 1;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
}
