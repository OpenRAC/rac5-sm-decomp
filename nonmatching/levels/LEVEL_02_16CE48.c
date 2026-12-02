/* Rykan V, pinned: 1328/1448 bytes, first difference +0x0.
 * Recover the distinct normalization lifetimes and pair-record alias assumptions. The tested divpad route crashes in cc1.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
} Object;

typedef struct {
    Object *object;
    unsigned char *probe;
} Record;

typedef struct {
    Record *record;
    unsigned char pad04[0x28];
} PairEntry;

extern int func_034730(int probe, int position, int mode);
extern void func_16E4B0(PairEntry *entry, float x, float z);
extern void func_014C20(void *position, void *out, int flags, float radius);

static inline float Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length < 2.3841858e-7f)
        return 0.0f;
    length = __builtin_sqrtf(length);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->z *= inverse;
    v->y *= inverse;
    return length;
}

void func_16CE48(PairEntry *entries, unsigned int first, unsigned int second,
                 Vec4 *firstDirection, Vec4 *secondDirection, float separation)
{
    Record *a = entries[first].record;
    Record *b = entries[second].record;
    Object *left = a->object;
    Object *right = b->object;
    Vec4 delta;
    float length;
    float adjustment;
    int sampleBoth = 1;

    Normalize(firstDirection);
    Normalize(secondDirection);
    delta.x = right->position.x - left->position.x;
    delta.y = right->position.y - left->position.y;
    delta.z = right->position.z - left->position.z;
    length = Normalize(&delta);
    if (length == 0.0f)
        delta = left->forward;

    adjustment = (separation - length) * -0.5f;
    left->position.x += delta.x * adjustment;
    left->position.y += delta.y * adjustment;
    left->position.z += delta.z * adjustment;
    func_034730((int)a->probe, (int)&left->position, a->probe[0x2C]);

    adjustment = (separation - length) * 0.5f;
    right->position.x += delta.x * adjustment;
    right->position.y += delta.y * adjustment;
    right->position.z += delta.z * adjustment;
    func_034730((int)b->probe, (int)&right->position, b->probe[0x2C]);

    if (0.0f < firstDirection->x * delta.x + firstDirection->y * delta.y + firstDirection->z * delta.z) {
        func_16E4B0(&entries[first], -delta.x, -delta.z);
        sampleBoth = 0;
    }
    if (secondDirection->x * delta.x + secondDirection->y * delta.y + secondDirection->z * delta.z < 0.0f) {
        func_16E4B0(&entries[second], delta.x, delta.z);
        sampleBoth = 0;
    }
    if (sampleBoth) {
        if (!(__builtin_fabsf(firstDirection->x) <= 1e-5f ||
              __builtin_fabsf(firstDirection->z) <= 1e-5f)) {
            func_16E4B0(&entries[second], delta.x, delta.z);
        } else {
            func_16E4B0(&entries[first], -delta.x, -delta.z);
            if (__builtin_fabsf(secondDirection->x) <= 1e-5f ||
                __builtin_fabsf(secondDirection->z) <= 1e-5f)
                func_16E4B0(&entries[second], delta.x, delta.z);
        }
    }

    func_014C20(&left->position, 0, 0, 0.2f);
    func_014C20(&right->position, 0, 0, 0.2f);
}
