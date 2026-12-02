/* USA LEVEL_01.REL [0x0B6B90, 0x0B6D74).
 * pinned/gnu-ee-trial. Linked body 496 B, retail body 484 B.
 * 111 differing words, first difference +0x0.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Recover the split aggregate spill and the repeated float store and reload sequence.
 */
struct Pair {
    unsigned int low;
    int high;
};

struct ProgressRecord {
    int field_00;
    int threshold;
};

struct ProgressConfig {
    char pad_00[0x1c74];
    int maximum;
};

struct ScreenState {
    char pad_00[0xfc8];
    unsigned int rank;
};

extern struct ScreenState D_00235140;
extern struct ProgressConfig *D_001F3FAC;
extern float D_001FC7F8[];
extern float D_001FC800[];
extern int D_001FC808[];
extern int D_001FC810[];
extern int D_001FC818[];
extern float D_001FC9B0[];
extern float D_001FC9B8[];

extern struct Pair func_03B3B0(void);
extern int func_027FF0(unsigned int);
extern void func_0B6E68(void);

void func_0B6B90(int index)
{
    union {
        struct Pair bits;
        float values[2];
    } progress;
    const struct ProgressRecord *current;
    const struct ProgressRecord *next;
    float scale;

    progress.bits = func_03B3B0();
    D_001FC800[index] = progress.values[0];
    D_001FC7F8[index] = progress.values[1];
    current = (const struct ProgressRecord *)func_027FF0(D_00235140.rank);
    next = (const struct ProgressRecord *)func_027FF0(D_00235140.rank + 1);
    if (current && next && current->threshold < next->threshold) {
        D_001FC818[index] = D_001F3FAC->maximum;
        D_001FC808[index] = current->threshold;
        D_001FC810[index] = next->threshold;
    } else {
        D_001FC808[index] = 0;
        D_001FC818[index] = 100;
        D_001FC810[index] = 100;
    }
    if (D_001FC9B0[index] != progress.values[0] ||
        D_001FC9B8[index] != progress.values[1]) {
        D_001FC9B0[index] = progress.values[0];
        D_001FC800[index] = progress.values[0];
        D_001FC7F8[index] = progress.values[1];
        scale = progress.values[1] == 0.0f ? 1.0f : progress.values[1];
        D_001FC7F8[index] = scale;
        D_001FC9B8[index] = scale;
        func_0B6E68();
    }
}
