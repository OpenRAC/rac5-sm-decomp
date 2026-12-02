/* LEVEL_16:0x0AFC20 retained candidate.
 * The pinned compiler links 668 of 680 bytes in LEVEL_16. The first
 * difference is at +0x08 in the menu address setup. Revisit the menu
 * pointer lifetime across the two switch cases and their shared tail.
 */
typedef struct {
    int **entries;
    unsigned int count;
} MenuSet;

typedef struct {
    unsigned char unknown00[8];
    unsigned int flags;
    unsigned char unknown0c[0x18];
    int preset;
    float first_horizontal;
    float first_vertical;
    float second_horizontal;
    float second_vertical;
    int alternate;
} ControlOptions;

extern ControlOptions *D_001A1AB4;
extern unsigned char *D_001A1AB8;
extern MenuSet D_001ACA98;
extern int D_001ACB40;
extern int D_001ACB48[];
extern int D_001AC418[];
extern int D_001AAA74;
extern int func_0A8990(MenuSet *set, unsigned int index, int stride, int value, int flag);
extern int func_0A8A18(char *table, unsigned int index, int first, int second);

void func_0AFC20(void)
{
    MenuSet *set = &D_001ACA98;

    switch (D_001ACB40) {
    case 0:
        func_0A8990(set, 0, 1, 0x1E9, 0);
        func_0A8990(set, 1, 1, D_001A1AB4->first_horizontal == 1.0f ? 0x1E1 : 0x1E0, 0);
        func_0A8990(set, 2, 1, D_001A1AB4->first_vertical == -1.0f ? 0x1E1 : 0x1E0, 0);
        func_0A8A18((char *)set, 3, 1, 1);
        func_0A8990(set, 3, 1, D_001ACB48[D_001A1AB4->preset], 0);
        break;
    case 1:
        func_0A8990(set, 0, 1, 0x1EA, 0);
        func_0A8990(set, 1, 1, D_001A1AB4->second_horizontal == -1.0f ? 0x1E1 : 0x1E0, 0);
        func_0A8990(set, 2, 1, D_001A1AB4->second_vertical == -1.0f ? 0x1E1 : 0x1E0, 0);
        func_0A8A18((char *)set, 3, 0, 1);
        break;
    }

    func_0A8A18((char *)set, 2, 1, 1);
    func_0A8990(set, 4, 1, D_001A1AB4->alternate ? 0x1D7 : 0x1D8, 0);
    func_0A8990(set, 5, 1, (D_001A1AB4->flags & 1) ? 0x1E1 : 0x1E0, 0);
    func_0A8990(set, 6, 1, *(int *)(D_001A1AB8 + 0x50) ? 0x1D7 : 0x1D8, 0);
    D_001AAA74 = D_001AC418[D_001ACB40];
}
