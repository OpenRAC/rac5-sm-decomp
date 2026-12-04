extern int func_1C5E78(char *, int);
extern void func_1C61B0(char *, int);
extern void func_1C34F8(char *, int, int);
extern void func_083E30(char *, char *, int, int, int, int, int, int, float, float, float, float);
extern char *D_003B392C;

void func_1C33E0(char *self, int val, int flag)
{
    unsigned char v;
    char *sub;
    char *g;

    v = (unsigned char)val;
    if (!func_1C5E78(self, val)) {
        return;
    }
    sub = *(char **)(self + 0x58);
    if (*(unsigned char *)(sub + 0xc0) == v && flag == 0) {
        return;
    }
    *(unsigned char *)(sub + 0xc0) = v;
    if (v < 6) {
        switch (v) {
        case 0:
            *(int *)(self + 0x70) = 0;
            *(unsigned char *)(sub + 0xc1) = 3;
            break;
        case 1:
            *(unsigned char *)(sub + 0xc1) = 4;
            break;
        case 2:
            *(unsigned char *)(sub + 0xc1) = 7;
            break;
        case 3:
            *(unsigned char *)(sub + 0xc1) = 14;
            break;
        case 4:
            *(unsigned char *)(sub + 0xc1) = 20;
            break;
        case 5:
            *(unsigned char *)(sub + 0xc1) = 29;
            break;
        }
    }
    func_1C61B0(self, v);
    if (!flag) {
        g = D_003B392C;
        if (g) {
            func_083E30(self, g, 0, 0, 0, 0, 0, 1,
                        *(float *)(g + 0x14), *(float *)(g + 0x18),
                        *(float *)(g + 0x1c), *(float *)(g + 0x20));
        }
        func_1C34F8(self, 0x14, 7);
    }
}
