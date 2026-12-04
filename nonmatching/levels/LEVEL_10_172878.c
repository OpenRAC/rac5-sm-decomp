/* USA LEVEL_10.REL at 0x172878. pinned linked 1152/1156 bytes.
 * 258 differing words. First difference +0x00.
 * Compare the three mode branches and spline expression grouping with accepted returning projectiles.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { Vec4 right, up, forward, position; } Matrix;
typedef struct Actor Actor;
typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Source;
typedef struct {
    Actor *target;
    Vec3 points[4];
    float rise;
    float base_y;
    float yaw;
} AmmoState;
struct Actor {
    Matrix transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    Source **source;
    AmmoState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};
typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x560];
    Actor *actor;
} Player;

extern Player D_0023E540;
extern void func_124488(Vec3 *x, Vec3 *y, Vec3 *z, float sx, float sy, float sz);
extern void func_1220E8(Matrix *matrix, float angle);
extern void func_123238(Matrix *dst, Matrix *local, Matrix *parent);
extern int func_1743A8(Actor *actor);
extern void func_172D00(Actor *object, unsigned char mode);
extern void func_172D80(Actor *object);
extern void func_07CCA0(Actor *object, int notify);

static __inline__ void Copy3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddScaled(Vec3 *dst, const Vec3 *src, float scale)
{
    dst->x += src->x * scale;
    dst->y += src->y * scale;
    dst->z += src->z * scale;
}

static __inline__ Vec3 *Position(Actor *actor)
{
    return &actor->transform.position.xyz;
}

void func_172878(Actor *object)
{
    AmmoState *state = object->state;

    if (state->target != 0 && (state->target->flags & 6))
        state->target = 0;

    switch (object->mode) {
    case 0:
        if (!((*object->source)->flags & 1)) {
            object->mode = 1;
            object->flags &= ~0x20u;
        }
        break;

    case 1: {
        Vec3 saved_position;
        Matrix rotation;
        float dx, dy, dz;

        state->rise += 1.0f / 30.0f;
        if (state->rise > 2.0f)
            state->rise = 2.0f;
        Position(object)->y = state->base_y + state->rise;
        Copy3(&saved_position, Position(object));
        func_124488(&object->transform.right.xyz, &object->transform.up.xyz,
                    &object->transform.forward.xyz, 2.0f, 2.0f, 2.0f);
        object->transform.forward.w = 0.0f;
        object->transform.up.w = 0.0f;
        object->transform.right.w = 0.0f;
        Position(object)->x = 0.0f;
        object->transform.position.w = 1.0f;
        Position(object)->y = 0.0f;
        Position(object)->z = 0.0f;
        state->yaw += 0.10471976548433304f;
        if (state->yaw > 3.1415927410125732f)
            state->yaw -= 6.2831854820251465f;
        func_1220E8(&rotation, state->yaw);
        func_123238(&object->transform, &rotation, &object->transform);
        Copy3(Position(object), &saved_position);

        if (func_1743A8(D_0023E540.actor)) {
            dx = D_0023E540.position.x - Position(object)->x;
            dy = D_0023E540.position.y - Position(object)->y;
            dz = D_0023E540.position.z - Position(object)->z;
            if (dx * dx + dy * dy + dz * dz < 49.0f) {
                state->target = D_0023E540.actor;
                func_172D00(object, 2);
            }
        }
        break;
    }

    case 2: {
        Actor *target = state->target;
        float step, zero, one, t, u, t2, u2, c1, c2;
        Vec3 next;

        if (target == 0) {
            func_07CCA0(object, 1);
            break;
        }
        object->timer -= 1.0f;
        if (object->timer <= 0.0f) {
            func_172D80(object);
            func_07CCA0(object, 1);
            break;
        }
        step = object->timer / 30.0f;
        zero = 0.0f;
        one = 1.0f;
        t = *(step < zero ? &zero : one < step ? &one : &step);
        u = 1.0f - t;
        t2 = t * t;
        u2 = u * u;
        c1 = ((u * 3.0f) * t) * t;
        c2 = ((u * 3.0f) * u) * t;

        Copy3(&state->points[3], Position(target));
        state->points[3].y += 4.0f;
        Copy3(&state->points[2], &state->points[3]);
        AddScaled(&state->points[2], &target->transform.forward.xyz, -5.0f);
        next.x = (t2 * t) * state->points[0].x;
        next.y = (t2 * t) * state->points[0].y;
        next.z = (t2 * t) * state->points[0].z;
        AddScaled(&next, &state->points[1], c1);
        AddScaled(&next, &state->points[2], c2);
        AddScaled(&next, &state->points[3], u2 * u);
        Copy3(Position(object), &next);
        break;
    }
    }
}
