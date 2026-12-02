/* LEVEL_19:0x170830 -- placement copy of LEVEL_01_1AB860.c: starts a timed state on the object, notifies a helper pair and adjusts a status byte. */

extern int D_001D16A0;
extern unsigned char D_001DFDB0[];
struct WAD_FILE_SOUND_BLOCK {
    unsigned int signature;
    char reserved_04[0xC];
    unsigned int flags;
    float value_14;
    float value_18;
    float value_1c;
    float value_20;
    int cleared_24;
};

extern struct WAD_FILE_SOUND_BLOCK *D_001BF4DC;

extern int func_021D08(int a0, int a1);
extern void func_06FE08(void *o, int a1, int a2, int a3, float f12, float f13);
extern void func_073660(void *a0, void *a1, int a2, int a3, int t0, int t1, int t2, int t3,
                        float f12, float f13, float f14, float f15);

void func_170830(char *a0)
{
    char *s0;
    int s1;
    struct WAD_FILE_SOUND_BLOCK *g;

    s0 = *(char **)(a0 + 0x58);
    s1 = func_021D08(8, *(int *)(*(char **)s0 + 0xF8));
    *(float *)(s0 + 0x10) = 60.0f;
    *(int *)(s0 + 0x14) = 3;
    func_06FE08(a0, 3, 0, 1, 0.1f, 0.0f);
    a0[0x45] = 8;
    *(int *)(s1 + 0x40) = *(int *)(s1 + 0x40) - 1;
    g = D_001BF4DC;
    if (g != 0) {
        func_073660(a0, g, 0, 0, 0, 0, 0, 1, g->value_14, g->value_18, g->value_1c, g->value_20);
    }
    if (D_001D16A0 == 7 && (D_001DFDB0[0xD] >= 1 && D_001DFDB0[0xD] <= 0x3F)) {
        D_001DFDB0[0xD] = 0x80;
    } else if (D_001D16A0 == 9 && (D_001DFDB0[0xD] >= 1 && D_001DFDB0[0xD] <= 0x3F)) {
        D_001DFDB0[0xD] = 0x80;
    }
}
