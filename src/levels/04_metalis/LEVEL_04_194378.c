extern char *D_00221CBC;
extern void func_194450(char *o, float t);
extern void func_083E30(char *o, char *sound, char **handle, int loop, int c4, int b1,
                        unsigned char prio, int b0, float f0, float f1, float f2, float f3);

void func_194378(char *a0, unsigned char a1)
{
    char *s2;
    char *asset;
    char **handle;

    s2 = *(char **)(a0 + 0x58);
    switch (a1) {
    case 0:
    case 4:
        func_194450(a0, 2.39026332f);
        break;
    case 1:
    case 5:
        func_194450(a0, 3.73809409f);
        break;
    case 2:
    case 3:
        handle = (char **)(s2 + 0x1C);
        asset = D_00221CBC;
        if (asset != 0) {
            func_083E30(a0, asset, handle, 0, 0, 0, 0, 1,
                        *(float *)(asset + 0x14), *(float *)(asset + 0x18),
                        *(float *)(asset + 0x1C), *(float *)(asset + 0x20));
        }
        s2[0x2E] = 0;
        *(int *)(a0 + 0x70) = 0;
        break;
    }
    a0[0x45] = a1;
}
