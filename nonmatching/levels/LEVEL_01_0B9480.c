/*
 * USA LEVEL_01.REL, func_0B9480.
 * 452 retail bytes, 464 linked bytes, first difference at +0x04.
 * Reopen when the sprite argument types and floating-point lifetimes have been resolved.
 */

typedef struct {
    int left;
    int vertical;
    int right;
    char pad_0C[0x48];
} Panel;

extern unsigned int D_001FC7A8[];
extern unsigned char D_001FC7B0[];
extern Panel D_00328948[];
extern int D_001FC9C0[];
extern int D_001FC9C8[];
extern unsigned char D_001FC9D8[];
extern unsigned char D_001FC9E0[];

extern int func_0B4E68(int index);
extern void func_0A8E80(int mode, float *offset);
extern void func_0AB500(Panel *panel);
extern int func_0A86B0(char *record);
extern void func_0AF400(int id, int layer, int x, int y, unsigned int color,
                       float scale_x, float scale_y, float a, float b);
extern int func_0B6020(int index);

void func_0B9480(int slot)
{
    Panel *panel;

    func_0A8E80(slot, (float *)func_0B4E68(4));
    if (D_001FC7B0[slot] != 0
            ? (D_001FC7A8[slot] & 8) != 0
            : D_001FC7A8[slot] != 0)
        func_0AB500(&D_00328948[slot]);

    if (D_001FC7A8[slot] != 0) {
        panel = &D_00328948[slot];
        func_0AF400(D_001FC9C0[slot], 1, panel->left + 1,
                   func_0A86B0((char *)panel), 0xFFFFFFFFU,
                   1.0f, 1.0f, 0.0f, 0.0f);
        func_0AF400(D_001FC9C8[slot], 1, panel->right - 1,
                   func_0A86B0((char *)panel), 0xFFFFFFFFU,
                   1.0f, 1.0f, 0.0f, 0.0f);
        if (D_001FC9D8[slot] != 0) {
            D_001FC9D8[slot] = 0;
            D_001FC9E0[slot] = 1;
            func_0B6020(10);
        }
    }
}
