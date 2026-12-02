/* USA LEVEL_01.REL:0x16E4C0, 788-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0.
 * 816 of 788 bytes compiled. First differing word +0x8. The qsort call
 * starts four bytes early.
 * Reopen: Review the candidate-array sizes and fourth target lane, then
 * recover the float branch schedule.
 */
typedef struct {
    void *actor;
    unsigned char *collision;
} Constraint;

extern float fmodf(float value, float period);
extern float fabsf(float value);
extern float cosf(float angle);
extern float sinf(float angle);
extern void qsort(void *base, unsigned int count, unsigned int width,
                  int (*compare)(const void *, const void *));
extern int func_16EED0(const void *left, const void *right);
extern int func_0309E0(unsigned char *collision, float *target, int check, float radius);

static __inline__ float wrap(float angle)
{
    const float pi = 3.14159265358979323846f;
    const float turn = 6.28318530717958647692f;

    angle = fmodf(angle, turn);
    if (angle < -pi)
        angle += turn;
    else if (pi <= angle)
        angle -= turn;
    return angle;
}

int func_16E4C0(Constraint *entry, float *angles, unsigned int count,
                 unsigned int selected, const float *center, float radius)
{
    const float gap = 0.78539816339744830962f;
    float candidates[24];
    float offsets[12];
    float target[4];
    float reference = angles[selected];
    unsigned int i;

    for (i = 0; i < count; ++i) {
        float offset = angles[i] - reference;

        candidates[2 * i] = wrap(offset + gap);
        candidates[2 * i + 1] = wrap(offset - gap);
        offsets[i] = wrap(offset);
    }
    qsort(candidates, 2 * count, sizeof(candidates[0]), func_16EED0);
    for (i = 0; i < 2 * count; ++i) {
        unsigned int other;
        float angle;

        for (other = 0; other < count; ++other)
            if (!(fabsf(offsets[other] - candidates[i]) < gap))
                break;
        if (other != count)
            continue;

        angle = candidates[i] + reference;
        target[0] = center[0] + radius * cosf(angle);
        target[1] = center[1];
        target[2] = center[2] + radius * sinf(angle);
        /* The original supplies three initialized coordinates in this slot. */
        if (func_0309E0(entry->collision, target, 1, 0.75f)) {
            angles[selected] = angle;
            ((float *)entry->collision)[0] = target[0];
            ((float *)entry->collision)[1] = target[2];
            return 1;
        }
    }
    return 0;
}
