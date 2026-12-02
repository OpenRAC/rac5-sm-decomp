/* USA LEVEL_01.REL [0x0B5CE8, 0x0B5FBC).
 * pinned/gnu-ee-trial. Linked body 740 B, retail body 724 B.
 * 172 differing words, first difference +0x8.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Recover the narrow icon induction and code generation for the draw helper's outgoing
 * stack slots.
 */
struct DisplayList;
struct DisplayListDoubleBuffer {
    char pad_00[0x54];
    struct DisplayList *current;
};

extern struct DisplayListDoubleBuffer db_dlist;
extern unsigned int D_001FC6C4;
extern unsigned int D_001FC6C8;
extern unsigned int D_001FC6D8[];
extern float D_001FC6E0[];
extern unsigned int D_001FC6E8[];

extern void func_0A8E80(int, float *);
extern unsigned int func_0A3CF0(unsigned int);
extern unsigned int func_0A3D20(unsigned int);
extern void func_0ACF28(unsigned int, short, short, short, short,
                        unsigned short, unsigned short, unsigned short,
                        unsigned short, unsigned int);
extern void func_0AD148(unsigned int, short, short, short, short, unsigned int);
extern void func_0AC4B0(short, short, short, short, unsigned int);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(
    struct DisplayList *, unsigned long, unsigned long);

void func_0B5CE8(int index)
{
    unsigned int color;

    func_0A8E80(index, 0);
    if (D_001FC6C4 != 0xffffffffu) {
        struct DisplayList *list = db_dlist.current;
        unsigned short width;
        unsigned short height;

        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        width = func_0A3CF0(D_001FC6C4) - 1;
        height = func_0A3D20(D_001FC6C4) - 1;
        color = (D_001FC6D8[index] << 24) | 0x00ffffff;
        func_0ACF28(D_001FC6C4, -32, -72, 64, 208, 1, 0, width, height, color);
        func_0ACF28(D_001FC6C4, -32, 208, 64, 344, 1, height, width, 0, color);
        func_0ACF28(D_001FC6C4, 416, -72, 512, 208, width, 0, 1, height, color);
        func_0ACF28(D_001FC6C4, 416, 208, 512, 344, width, height, 1, 0, color);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    }
    if (D_001FC6C8 != 0xffffffffu) {
        int count = (int)(D_001FC6E0[index] * 7.0f + 1.0f);
        short top = 200;
        short bottom = 216;

        color = (D_001FC6D8[index] << 24) | 0x00ffffff;
        if (count > 0) {
            do {
                func_0AD148(D_001FC6C8, 440, top, 472, bottom, color);
                top -= 20;
                bottom -= 20;
            } while (--count != 0);
        }
    }

    color = (D_001FC6E8[index] & 0x00ffffff) | (D_001FC6D8[index] << 24);
    func_0AC4B0(239, 40, 241, 104, color);
    func_0AC4B0(239, 168, 241, 232, color);
    func_0AC4B0(144, 135, 208, 137, color);
    func_0AC4B0(272, 135, 336, 137, color);
}
