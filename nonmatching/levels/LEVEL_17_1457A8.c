/* USA LEVEL_17.REL:0x1457A8.
 * Pinned -O2 -G0 SN link: 816/788 bytes, 130 differing words. First byte
 * differs at +0x8.
 * The angle search retains separate candidate and exclusion arrays and the
 * original comparator. Recover the loop induction and scratch vector storage
 * before retrying.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    void *actor;
    unsigned char *collision;
} Contact;

extern float fmodf(float x, float divisor);
extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern void qsort(void *base, unsigned int count, unsigned int stride,
                  int (*compare)(const void *, const void *));
extern int func_1461D0(const void *a, const void *b);
extern int func_02E100(unsigned char *collision, float *position, int check, float tolerance);

static __inline__ float wrap_angle(float angle)
{
    float wrapped = fmodf(angle, 6.2831855f);
    if (wrapped < -3.1415927f)
        wrapped += 6.2831855f;
    else if (wrapped >= 3.1415927f)
        wrapped -= 6.2831855f;
    return wrapped;
}

int func_1457A8(Contact *contact, float *angles, unsigned int count,
                unsigned int choice, const Vec3 *center, float radius)
{
    float candidates[24];
    float rejected[12];
    unsigned int i, j, used = 0;
    float chosen = angles[choice];

    for (i = 0; i < count; ++i) {
        float delta = angles[i] - chosen;
        candidates[2 * i] = wrap_angle(delta + 0.7853982f);
        candidates[2 * i + 1] = wrap_angle(delta - 0.7853982f);
        rejected[used++] = wrap_angle(delta);
    }

    qsort(candidates, used * 2, sizeof(candidates[0]), func_1461D0);
    for (i = 0; i < used * 2; ++i) {
        float position[4];
        float angle;

        for (j = 0; j < used; ++j) {
            if (fabsf(rejected[j] - candidates[i]) < 0.7853982f)
                break;
        }
        if (j != used)
            continue;

        angle = candidates[i] + chosen;
        position[0] = center->x + radius * cosf(angle);
        position[1] = center->y;
        position[2] = center->z + radius * sinf(angle);
        /* The collision path uses only the three coordinates. */
        position[3] = 0.0f;
        if (func_02E100(contact->collision, position, 1, 0.75f)) {
            float *point = (float *)contact->collision;
            angles[choice] = angle;
            point[0] = position[0];
            point[1] = position[2];
            return 1;
        }
    }
    return 0;
}
