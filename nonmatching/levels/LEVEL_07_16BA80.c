/* USA LEVEL_07.REL 0x16BA80.
 * Profile pinned linked 1404/1544 bytes.
 * 381 differing words, starting at +0x8.
 * Next trial. Compare the target-direction stack record and the lifetime of the
 * motion pointer across each setup call.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char reserved[0x24];
    unsigned int hash;
    char rest[0x1C];
} Entry;

typedef struct {
    char reserved[0x34];
    Entry *entries;
    unsigned int count;
} Level;

typedef struct {
    Vec3 velocity;
    char reserved[4];
    Vec3 heading;
} Motion;

typedef struct {
    Vec4 right, up, forward, position;
    char reserved[0x18];
    Motion *motion;
} Actor;

extern Level *D_0021B090;
extern Vec3 D_0022CB88;
extern const float D_00234E60[], D_00234E78[];

extern Actor *func_07E6D8(Entry *, unsigned int, Actor *, int);
extern void func_1DCB70(Actor *, Motion *, const float *, const Vec4 *, signed char);
extern float sqrtf(float), cosf(float), sinf(float);
extern int rand(void);
extern void *memset(void *, int, unsigned int);

static inline void normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length < 2.384185791015625e-7f) {
        return;
    }
    inverse = 1.0f / sqrtf(length);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline void set_orientation(Actor *actor, Motion *motion, const float *settings)
{
    actor->right.x = D_0022CB88.y * actor->forward.z - D_0022CB88.z * actor->forward.y;
    actor->right.y = D_0022CB88.z * actor->forward.x - D_0022CB88.x * actor->forward.z;
    actor->right.z = D_0022CB88.x * actor->forward.y - D_0022CB88.y * actor->forward.x;
    actor->right.w = 0.0f;
    normalize(&actor->right);

    actor->up.x = actor->forward.y * actor->right.z - actor->forward.z * actor->right.y;
    actor->up.y = actor->forward.z * actor->right.x - actor->forward.x * actor->right.z;
    actor->up.z = actor->forward.x * actor->right.y - actor->forward.y * actor->right.x;
    actor->right.w = 0.0f;
    actor->up.w = 0.0f;
    actor->forward.w = 0.0f;
    actor->position.w = 1.0f;
    func_1DCB70(actor, motion, settings, &actor->forward, -1);
    motion->heading.x = actor->forward.x;
    motion->heading.y = actor->forward.y;
    motion->heading.z = actor->forward.z;
}

void func_16BA80(Actor *owner, const Vec3 *position, int facing, const Actor *target)
{
    Entry *entry = 0;
    Actor *actor;
    Motion *motion;
    unsigned int i;

    for (i = 0; i < D_0021B090->count; ++i) {
        if (D_0021B090->entries[i].hash == 0xD22AC31Au) {
            entry = &D_0021B090->entries[i];
            break;
        }
    }
    if (entry == 0) {
        return;
    }
    actor = func_07E6D8(entry, 0xE41992E7u, owner, 0xFF);
    if (actor == 0) {
        return;
    }

    motion = actor->motion;
    actor->position.x = position->x;
    actor->position.y = position->y;
    actor->position.z = position->z;
    if (target != 0) {
        actor->forward.x = target->position.x - actor->position.x;
        actor->forward.y = (target->position.y + 1.0f) - actor->position.y;
        actor->forward.z = target->position.z - actor->position.z;
        normalize(&actor->forward);
        set_orientation(actor, motion, D_00234E78);
    } else {
        Vec4 direction;
        float right_x = actor->right.x;
        float right_z = actor->right.z;
        float angle;

        if (facing == 0) {
            right_x = -right_x;
            right_z = -right_z;
        }
        memset(&direction, 0, sizeof(direction));
        direction.w = 1.0f;
        angle = (float)rand() * 4.656612873077393e-10f;
        angle = (angle + angle) * 3.1415927410125732f;
        direction.x = cosf(angle);
        direction.z = sinf(angle);
        if (direction.x * right_x + direction.z * right_z < 0.0f) {
            direction.x = -direction.x;
            direction.z = -direction.z;
        }
        actor->forward = direction;
        set_orientation(actor, motion, D_00234E60);
    }
}
