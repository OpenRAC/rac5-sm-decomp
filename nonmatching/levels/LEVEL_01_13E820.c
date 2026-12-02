/* LEVEL_01:0x13E820 -- allocate and initialize an oriented effect. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    Vec3 secondary_velocity;
    Vec3 direction;
    Vec3 velocity;
    float spin;
} State;

typedef struct {
    Vec4 right, up, forward, position;
    char pad40[0x18];
    State *state;
} Obj;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1c];
} ClassEntry;

typedef struct {
    char pad00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassList;

extern ClassList *D_00206D90;

static __inline__ ClassEntry *FindClass(unsigned int id)
{
    ClassList *list = D_00206D90;
    unsigned int i;

    for (i = 0; i < list->count; ++i) {
        ClassEntry *entry = &list->entries[i];
        if (entry->id == id)
            return entry;
    }
    return 0;
}

extern Obj *func_07C558(ClassEntry *entry, unsigned int variant, const void *matrix, int state);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

Obj *func_13E820(const Obj *source, const Vec3 *position, const Vec3 *forward, float speed)
{
    ClassEntry *entry = FindClass(0x223a1cceU);
    Obj *obj = entry != 0 ? func_07C558(entry, 0x223a1cceU, 0, 0xff) : 0;
    State *state;
    float length_squared, angle, cosine, sine, horizontal;

    if (obj == 0)
        return 0;

    state = obj->state;
    Copy(&obj->forward.v, forward);
    obj->forward.w = 0.0f;
    obj->right.v.x = source->up.v.y * obj->forward.v.z - source->up.v.z * obj->forward.v.y;
    obj->right.v.y = source->up.v.z * obj->forward.v.x - source->up.v.x * obj->forward.v.z;
    obj->right.w = 0.0f;
    obj->right.v.z = source->up.v.x * obj->forward.v.y - source->up.v.y * obj->forward.v.x;
    length_squared = obj->right.v.x * obj->right.v.x + obj->right.v.y * obj->right.v.y
                   + obj->right.v.z * obj->right.v.z;
    if (!(length_squared < 2.384185791015625e-7f))
        Scale(&obj->right.v, &obj->right.v, 1.0f / sqrtf(length_squared));
    Cross(&obj->up.v, &obj->forward.v, &obj->right.v);
    obj->up.w = 0.0f;
    Copy(&obj->position.v, position);
    obj->position.w = 1.0f;

    Scale(&state->velocity, forward, speed);
    Scale(&state->secondary_velocity, &source->up.v, -0.011111112f);
    state->direction.z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    horizontal = sqrtf(1.0f - state->direction.z * state->direction.z);
    state->direction.x = cosine * horizontal;
    state->direction.y = sine * horizontal;
    state->spin = (float)rand() * 4.656612873077393e-10f * 0.104719765f + 0.104719765f;
    return obj;
}

/* Isolated link at LEVEL_01.REL 0x13E820 with gnu-ee-trial / gnu-ee-trial:
 * 1028 of 1080 bytes, 260 differing words, first at +0x0.
 * Verify the spawn callback contract across placements and recover the retail
 * sqrt scheduling and stack organization against a supported adjacent
 * control.
 */
