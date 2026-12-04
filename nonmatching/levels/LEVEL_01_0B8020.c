/* USA LEVEL_01.REL [0x0B8020, 0x0B8594).
 * pinned/gnu-ee-trial. Linked body 1384 B, retail body 1396 B.
 * 340 differing words, first difference +0x8.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Resolve the live display state across both progress-bar branches and compare the
 * multiplayer variants before a new source trial.
 */
struct Rect {
    int left, top, right, bottom;
};

struct PanelInput {
    char pad_00[0x18];
    unsigned int color;
};

extern float D_001FC800[];
extern float D_001FC7F8[];
extern unsigned int D_001FC808[];
extern unsigned int D_001FC810[];
extern unsigned int D_001FC818[];
extern unsigned int D_001FC820[];
extern const char D_00212168[];

extern float *func_0B4E68(int);
extern void func_0A8E80(int, float *);
extern void func_0AEAA8(int, unsigned int, float);
extern int func_0AE708(int, void *, float);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern void func_0AC4B0(short, short, short, short, unsigned int);
extern float ceilf(float);
extern int func_0A86E0(int *);
extern void func_0AC540(float, float, short, short, short, short,
                        unsigned int, unsigned int, unsigned int, unsigned int, float);
extern void func_0A8CA0(int);
extern int sprintf(char *, const char *, ...);
extern int func_0A8680(void *);
extern void func_0AA790(short, short, const char *);

void func_0B8020(int index, const struct PanelInput *input)
{
    struct Rect progress, rank;
    char text[64];
    int current, total;
    int filled, width;
    unsigned int lower, upper, points;
    int right;
    float ratio;

    func_0A8E80(index, func_0B4E68(2));
    func_0AEAA8(0xf, 0xffffffffu, 0.0f);
    func_0AE708(0x48, &progress, 0.0f);
    func_0AF400(0x48, 0, 0, 0, input->color, 1.0f, 1.0f, 0.0f, 0.0f);

    func_0AC4B0((short)(progress.left - 1), (short)(progress.top - 1),
                (short)(progress.right + 1), (short)(progress.bottom + 2), 0xa0202020u);
    func_0AC4B0(progress.left, progress.top, progress.right, progress.bottom, 0xff000000u);

    current = (int)ceilf(D_001FC800[index]);
    total = (int)ceilf(D_001FC7F8[index]);
    ratio = (float)(unsigned int)current / (float)(unsigned int)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = (int)(ratio * (float)(func_0A86E0(&progress.left) - 2));
    if (D_001FC800[index] > 0.0f && filled < 2)
        filled = 2;
    func_0AC540(1.0f, 1.0f, (short)(progress.left + 1), progress.top,
                (short)(progress.left + filled), progress.bottom,
                0xff09a5d0u, 0xff1c35ffu, 0xff09a5d0u, 0xff1c35ffu, 0.0f);
    if (D_001FC7F8[index] < 100.0f)
        func_0AC4B0((short)(progress.left + filled), progress.top, progress.right,
                    progress.bottom, 0x20000000u);

    func_0AE708(0x47, &rank, 0.0f);
    func_0AC4B0((short)(rank.left - 1), (short)(rank.top - 1),
                (short)(rank.right + 1), (short)(rank.bottom + 2), 0xa0202020u);
    func_0AC4B0(rank.left, rank.top, rank.right, rank.bottom, 0xff000000u);
    lower = D_001FC808[index];
    points = D_001FC818[index];
    upper = D_001FC810[index];
    width = func_0A86E0(&rank.left);
    right = rank.left + (short)(int)((float)width *
            ((float)(points - lower) / ((float)(upper - lower) + 0.0001f)));
    rank.right = right == rank.left ? right + 2 : right;
    func_0AC540(1.0f, 1.0f, (short)(rank.left + 1), rank.top,
                (short)(rank.right - 1), rank.bottom,
                D_001FC820[index], 0xff60ffffu, D_001FC820[index], 0xff60ffffu, 0.0f);

    func_0AE708(0x49, &progress, 0.0f);
    sprintf(text, D_00212168, current, total);
    func_0A8CA0(input->color);
    func_0AA790(func_0A8680(&progress), progress.bottom, text);
}
