extern void func_038228(int a0, char *a1);
extern void func_117290(int a0);
extern void func_0A7F48(int a0, char *a1, int a2);
extern char D_001D3F50[];
extern char D_001D3F38[];

void func_150228(char *a0, int a1)
{
    int *s2 = *(int **)(a0 + 0x58);
    int i;

    if (a1 != 0) {
        func_038228(a1, a0);
        *s2 = a1;
        a0[0x45] = 1;
        func_117290(a1);
    }

    for (i = 0; i < 2; i++) {
        if (s2[1] != 0) {
            do { func_0A7F48(i, D_001D3F38, 0x69A); } while (0);
        } else {
            func_0A7F48(i, D_001D3F50, 0x699);
        }
    }
}
