/*
 * pinned links 804/788 bytes, 150 different words, first byte +0x0.
 * Confirm the maximum angle count, the probe's unwritten fourth component
 * and the original loop lifetimes. Preserve the positions of the named
 * fmodf, qsort, cosf and sinf relocations.
 */
/* Test candidate headings at the angular limits of neighboring headings. */
struct Vec3 {
    float x, y, z;
};

struct Contact {
    void *actor;
    unsigned char *test;
};

extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern int func_147460(const void *, const void *);
extern int func_02E528(unsigned char *, float *, int, float);

static __inline__ float wrap(float angle)
{
    const float pi = 3.14159274f;
    const float turn = 6.28318548f;
    float reduced = fmodf(angle, turn);

    if (reduced < -pi)
        reduced += turn;
    else if (reduced >= pi)
        reduced -= turn;
    return reduced;
}

int func_146A38(struct Contact *contact, float *headings, unsigned int count,
                unsigned int index, const struct Vec3 *origin, float distance)
{
    float candidates[24];
    float neighbors[12];
    const float limit = 0.785398185f;
    float original = headings[index];
    unsigned int i, j;

    for (i = 0; i < count; ++i) {
        float relative = headings[i] - original;
        candidates[2 * i] = wrap(relative + limit);
        candidates[2 * i + 1] = wrap(relative - limit);
        neighbors[i] = wrap(relative);
    }
    qsort(candidates, 2 * count, sizeof(float), func_147460);

    for (i = 0; i < 2 * count; ++i) {
        float relative = candidates[i];
        for (j = 0; j < count; ++j) {
            if (__builtin_fabsf(neighbors[j] - relative) < limit)
                break;
        }
        if (j == count) {
            float heading = relative + original;
            float position[4];
            position[0] = origin->x + distance * cosf(heading);
            position[1] = origin->y;
            position[2] = origin->z + distance * sinf(heading);
            if (func_02E528(contact->test, position, 1, 0.75f) != 0) {
                headings[index] = heading;
                ((float *)contact->test)[0] = position[0];
                ((float *)contact->test)[1] = position[2];
                return 1;
            }
        }
    }
    return 0;
}
