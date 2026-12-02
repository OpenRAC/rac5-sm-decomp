/* USA LEVEL_18.REL:0x15C308, spawn auxiliary objects from the selected layout. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Row {
    Vec3 vector;
    float w;
} Row;

typedef struct Transform {
    Row x, y, z, origin;
} Transform;

typedef struct State {
    char pad00[0x189];
    signed char layout;
} State;

typedef struct Object {
    Transform transform;
    char pad40[0x18];
    State *state;
    char pad5C[0x18];
    unsigned short mask;
    char pad76;
    unsigned char visible;
} Object;

typedef struct Layout {
    unsigned char models[5];
    unsigned char angles[5];
    char pad0A[0xE];
    unsigned char mask_bit;
    char pad19[3];
} Layout;

extern Layout D_001D6410[];
extern Vec3 D_001D63D8[], D_001D6270, D_001CE2C8;
extern int D_001D6400[];
extern char D_001D6480[], D_001D6498[];
extern float fmodf(float, float);
extern float cosf(float);
extern float sqrtf(float);
extern void func_102DB8(Vec3 *, Transform *, Vec3 *);
extern void func_102C80(Vec3 *, Transform *, Vec3 *);
extern Object *func_17AEC0(int, int, int, int, int);

static __inline__ void normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (2.384185791015625e-7f <= length2) {
        float inv = 1.0f / sqrtf(length2);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_15C308(Object *object)
{
    int index = object->state->layout;
    const Layout *layout;
    unsigned int i;

    if (index >= 4)
        return;
    layout = &D_001D6410[index];
    for (i = 0; i < 5; ++i) {
        unsigned int model = layout->models[i];
        unsigned int code;
        float angle, c, s;
        Vec3 pos, local_dir;
        Transform transform;
        Object *spawn;

        if (model == 0xFF)
            continue;
        code = layout->angles[i];
        if (code == 0xFF)
            continue;
        angle = fmodf((float)code * 1.7507043f, 6.2831855f);
        if (angle < -3.1415927f)
            angle += 6.2831855f;
        else if (angle >= 3.1415927f)
            angle -= 6.2831855f;
        c = cosf(angle);
        s = sqrtf(1.0f - c * c);
        if (angle < 0.0f)
            s = -s;
        pos.x = c * D_001D63D8[model].x;
        pos.y = D_001D63D8[model].y;
        pos.z = s * D_001D63D8[model].x;
        local_dir.x = pos.x - D_001D6270.x;
        local_dir.y = pos.y - D_001D6270.y;
        local_dir.z = pos.z - D_001D6270.z;
        normalize(&local_dir);
        func_102DB8(&pos, &object->transform, &pos);
        func_102C80(&local_dir, &object->transform, &local_dir);
        transform.z.vector.x = s;
        transform.z.vector.y = 0.0f;
        transform.z.vector.z = -c;
        cross(&transform.x.vector, &D_001CE2C8, &transform.z.vector);
        normalize(&transform.x.vector);
        cross(&transform.y.vector, &transform.z.vector, &transform.x.vector);
        transform.x.w = 0.0f;
        transform.y.w = 0.0f;
        transform.z.w = 0.0f;
        transform.origin.vector = pos;
        transform.origin.w = 1.0f;
        spawn = func_17AEC0((int)D_001D6480, (int)D_001D6498, D_001D6400[model],
                            (int)&transform, (int)&local_dir);
        if (spawn)
            spawn->visible = 0;
    }
    object->mask = ~(1U << (layout->mask_bit & 31));
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1128/1156 bytes and 283 differing words. First difference at +0x0.
 * Trace the layout data and aggregate lifetime across the transform and spawn boundaries.
 */
