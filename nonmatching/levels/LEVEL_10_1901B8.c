/* Provisional C reconstruction.
 * LEVEL_10.REL 0x1901B8 280/284 bytes, first differing word +0x18, 55 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Find an evidenced live base for the separate +0x30 addition; GCC currently folds it into the data relocation.
 */

typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    void *volume;
} LocalState;

typedef struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    LocalState *data;
} Moby;

extern char D_0023E540[];
extern int func_084D08(void *, const float *);
extern char *func_130310(int);
extern void func_0B6680(void *, void *, void *, void *);
extern int func_0882F0(int);
extern void func_026088(int, int, int, int, int, int, int);
extern void func_1902D8(Moby *);
extern Vector *func_019E80(Vector *);
extern int func_0A19F0(int);

void func_1901B8(Moby *moby)
{
    LocalState *data = moby->data;
    union {
        Vector vector;
        unsigned int words[3];
    } state;

    switch (moby->state) {
    case 0:
        if (func_084D08(data->volume, (const float *)(D_0023E540 + 0x30))) {
            func_0B6680(0, func_130310(0x26C), 0, 0);
            if ((func_0882F0(1) & 0x1000) != 0) {
                func_026088(7, 1, (int)func_1902D8, 0, (int)moby, -1, 1);
            }
        }
        break;
    case 1:
        moby->state = 2;
        break;
    case 2:
        func_019E80(&state.vector);
        if (state.words[0] != 7) {
            func_0A19F0(0);
            func_026088(1, 0, 0, 0, 0, -1, 1);
        }
        moby->state = 0;
        break;
    }
}
