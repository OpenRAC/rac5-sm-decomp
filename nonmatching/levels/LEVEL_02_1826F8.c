/*
 * USA LEVEL_02.REL 0x1826F8. pinned GCC, GNU EE assembler, SN linker, -quiet -O2
 * -G0.
 * 820 of 788 bytes, 147 differing words, first changed byte +0x8.
 * Collision direction selection sorts absolute angular deviations, tests
 * directions and updates the pair state. The caller supplies pair, angle array,
 * count, selected index, origin and an FP radius.
 * Determine the original scratch capacity and the fourth component observed by
 * collision callbacks, then retest angle lifetimes and qsort order.
 */

typedef struct {
    void *body;
    unsigned char *contact;
} Pair;

extern float fmodf(float, float);
extern float fabsf(float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern int func_183108(const void *, const void *);
extern int func_031128(unsigned char *, float *, int, float);

static __inline__ float wrap_angle(float value)
{
    const float pi = 3.1415927f;
    const float full_turn = 6.2831855f;

    value = fmodf(value, full_turn);
    if (value < -pi)
        value += full_turn;
    else if (pi <= value)
        value -= full_turn;
    return value;
}

int func_1826F8(Pair *pair, float *angles, unsigned int count,
                 unsigned int selected, const float origin[3], float radius)
{
    const float half_width = 0.7853982f;
    float boundaries[24], centers[12];
    float position[4];
    float base = angles[selected];
    unsigned int i, j;

    for (i = 0; i < count; i++) {
        float relative = angles[i] - base;
        boundaries[i * 2] = wrap_angle(relative + half_width);
        boundaries[i * 2 + 1] = wrap_angle(relative - half_width);
        centers[i] = wrap_angle(relative);
    }

    qsort(boundaries, count * 2, sizeof(boundaries[0]), func_183108);
    for (i = 0; i < count * 2; i++) {
        float angle;
        for (j = 0; j < count; j++) {
            if (fabsf(centers[j] - boundaries[i]) < half_width)
                break;
        }
        if (j != count)
            continue;

        angle = boundaries[i] + base;
        position[0] = origin[0] + radius * cosf(angle);
        position[1] = origin[1];
        position[2] = origin[2] + radius * sinf(angle);
        position[3] = 0.0f;
        if (func_031128(pair->contact, position, 1, 0.75f)) {
            angles[selected] = angle;
            ((float *)pair->contact)[0] = position[0];
            ((float *)pair->contact)[1] = position[2];
            return 1;
        }
    }
    return 0;
}
