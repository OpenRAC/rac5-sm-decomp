/* Retained reconstruction for LEVEL_02.REL [0x16AF28, 0x16B22C).
 *
 * The gnu-ee-trial-divpad SN link emitted 736 of 772 bytes. 188 words differ. First
 * difference +0x4.
 *
 * Object and motion descriptor pointers. Result 4 returns one when the horizontal
 * displacement is within tolerance. The other paths update the two state bits or restore all
 * four position components.
 *
 * Review overlap between the path query output and the subsequent direction temporary.
 * Recover the aliased motion data contract and 013A90 call schedule.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct Object Object;
typedef struct R R;
typedef struct Hit Hit;

typedef struct {
    float stiffness, damping, cap;
} Spring;

typedef struct {
    Vec3 path_motion;
    Spring turn;
    float field_18, field_1c;
} Motion;

typedef struct {
    char pad00[0x14];
    R *zone;
    char pad18[8];
    char path[0x10];
    float velocity_x;
    float velocity_z;
    char pad38[0x14];
    unsigned char edge;
    char pad4d[0xc];
    unsigned char flags;
} State;

typedef struct {
    char pad00[0x3c];
    float vertical_speed;
    char pad40[0x14];
    Object *contact;
    float contact_y;
} Work;

struct Object {
    char pad00[0x30];
    Vec4 position;
    char pad40[5];
    unsigned char mode;
    char pad46[0xe];
    State *state;
    Work *work;
};

typedef struct {
    Vec4 position;
    Object *object;
    int kind;
} PathResult;

extern void func_037710(char *, int);
extern unsigned int func_034100(char *, Object *, Motion *, int, PathResult *);
extern void func_16B840(Object *, unsigned char, unsigned char);
extern char *func_01ACB0(void);
extern void func_013A90(Object *, float *, float *, const Vec3 *, const Spring *);
extern void func_1698B8(Object *, int, int);
extern int func_16F9F8(R *, float *);
extern int func_014C70(Vec3 *, float *, Hit *, float);
extern float D_00222B44;
extern float sqrtf(float);

int func_16AF28(Object *object, Motion *motion)
{
    State *state = object->state;
    Vec4 old_position = object->position;
    unsigned char old_edge = state->edge;
    PathResult hit;
    unsigned int result;
    Work *work;

    func_037710((char *)object, 0);
    result = func_034100(object->state->path, object, motion, 0, &hit);
    work = object->work;
    if (result < 3 && hit.kind == 2) {
        work->contact = hit.object;
        work->contact_y = hit.object->position.xyz.y;
    } else {
        work->contact = 0;
    }
    func_037710((char *)object, 1);
    func_16B840(object, old_edge, state->edge);

    if (result == 0) {
        const Vec3 *target = (const Vec3 *)func_01ACB0();
        Vec3 direction;
        float length_sq;

        direction.x = target->x - object->position.xyz.x;
        direction.y = 0.0f;
        direction.z = target->z - object->position.xyz.z;
        length_sq = direction.x * direction.x + direction.z * direction.z;
        if (!(length_sq < 2.384185791015625e-7f)) {
            float scale = 1.0f / sqrtf(length_sq);
            direction.x *= scale;
            direction.z *= scale;
        }
        func_013A90(object, &state->velocity_x, &state->velocity_z, &direction, &motion->turn);
    } else if (result == 4) {
        float dx = old_position.xyz.x - object->position.xyz.x;
        float dz = old_position.xyz.z - object->position.xyz.z;

        if (dx * dx + dz * dz <= 0.09f)
            return 1;

        if (!(state->flags & 8)) {
            state->flags |= 4;
            object->work->vertical_speed -= D_00222B44;
            object->position.xyz.y += object->work->vertical_speed;
        } else {
            object->position = old_position;
            func_1698B8(object, object->mode, 3);
        }
        return 0;
    }

    if ((state->flags & 8) && !func_16F9F8(state->zone, &object->position.xyz.x))
        state->flags &= ~8;
    state->flags &= ~4;
    if (result == 0 && func_014C70(&object->position.xyz, 0, 0, 0.2f) == 0)
        state->flags |= 4;
    return 0;
}
