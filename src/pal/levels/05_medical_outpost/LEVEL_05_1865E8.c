/* RAC5 role
 * Symbol: func_1865E8
 * Name: Lvl05MiniBoss_SetState
 * Kind: descriptive
 * Subsystem: Medical Outpost / Mini boss
 * Confidence: high
 * Behavior: Starts a new state of the level 5 mini boss. In the turning and
 *   attack states it asks func_186FB0 for the direction to the player and,
 *   when the boss does not face it closely enough, plays the turn animation
 *   first; otherwise it plays the animation of the state, sets its speed, and
 *   for the attack states spawns the falling marker with func_182680. In the
 *   wander state it picks a random point 40 units away inside the volume, or
 *   the opposite one. In the last state it places the shared camera matrix
 *   with func_1881B8 and starts a camera move. It then stores the state.
 * Evidence: The accepted function at LEVEL_05:0x185178 is named
 *   Lvl05MiniBossActivate and the accepted function at LEVEL_05:0x182680
 *   SpawnFallingMarker. The exact function at LEVEL_05:0x186E08 chooses the
 *   state that is passed here, and LEVEL_05:0x1880E8 calls this one with its
 *   result. func_082088 and func_082210 test and clamp a point against the
 *   volume of the object. The names of the single states are not established.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x187A40
 */

/* LEVEL_05.REL:0x187A40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Volume Volume;
typedef struct Marker Marker;

typedef struct Links {
    Volume *volume;
} Links;

typedef struct Animation {
    char pad00[8];
    float speed;
} Animation;

typedef struct Data {
    Vec2 direction;
    Vec3 start;
    Vec3 target;
    char pad20[0x18];
    Marker *marker;
    char pad3C[8];
    unsigned char last_attack;
    unsigned char dropped;
} Data;

typedef struct Object {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char step;
    char pad47;
    Animation *animation;
    char pad4C[8];
    Links *links;
    Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float time;
} Object;

typedef struct CameraRecord CameraRecord;

extern char D_00001370[];
extern Matrix D_00206CC0;
extern Vec4 D_00206D78;
extern CameraRecord D_0038E300;
extern Matrix D_0038E370;

extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);

extern Matrix *func_0011D8(void);
extern void func_001740(int slot, char *update, Matrix *data, Matrix *from, CameraRecord *record, float scale);
extern void func_07A398(Object *object, unsigned int animation, float blend, int start, int restart, float time);
extern int func_082088(const Volume *volume, const Vec3 *point);
extern int func_082210(Volume *volume, Vec3 *point);
extern void func_085740(unsigned int value);
extern Marker *func_182680(Object *object);
extern void func_186FB0(Object *object, Vec3 *target, Vec2 *direction, float *distance);
extern void func_1881B8(Object *object);

static __inline__ float Facing(Object *object, Vec3 *target, Vec2 *direction, float *distance)
{
    Vec4 *forward = &object->forward;
    float facing;

    forward->x *= 0.2f;
    forward->z *= 0.2f;
    func_186FB0(object, target, direction, distance);
    facing = direction->x * forward->x + direction->y * forward->z;
    forward->x *= 5.0f;
    forward->z *= 5.0f;
    return facing;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Travel(Vec3 *out, const Vec4 *from, const Vec3 *direction, float distance)
{
    out->x = from->x + direction->x * distance;
    out->z = from->z + direction->z * distance;
}

static __inline__ void ClearDirection(Data *data)
{
    data->direction.x = D_00206D78.x;
    data->direction.y = D_00206D78.z;
}

void func_1865E8(Object *object, int state)
{
    Links *links = object->links;
    Data *data = object->data;
    Vec3 direction;
    Vec3 target;

    switch (state) {
    case 1:
    case 2:
    case 3:
        break;
    case 4: {
        float distance;

        if (Facing(object, &target, (Vec2 *)&direction, &distance) < 0.99f) {
            func_07A398(object, 15, 0.125f, 0, 1, 0.0f);
            object->animation->speed = 0.5f;
            ClearDirection(data);
            object->step = 0;
        } else {
            func_07A398(object, 16, 0.125f, 0, 1, 0.0f);
            object->time = distance + 3.0f;
            object->animation->speed = 0.25f;
            object->step = 1;
        }
        break;
    }
    case 5: {
        float angle;
        Vec3 *destination = &data->target;

        func_07A398(object, 7, 0.125f, 0, 1, 0.0f);
        Copy(&data->start, &object->position);
        angle = rand() * 4.656612873077393e-10f * 2.0f * 3.1415927f;
        direction.x = cosf(angle);
        direction.z = sinf(angle);
        direction.y = 0.0f;
        Travel(destination, &object->position, &direction, 40.0f);
        if (!func_082088(links->volume, destination)) {
            direction.x = -direction.x;
            direction.y = -direction.y;
            direction.z = -direction.z;
            Travel(destination, &object->position, &direction, 40.0f);
        }
        destination->y = 26.876f;
        func_082210(links->volume, destination);
        object->time = 0.0f;
        object->step = 1;
        break;
    }
    case 6: {
        Vec3 player;
        float distance;

        if (Facing(object, &player, (Vec2 *)&direction, &distance) < 0.99f) {
            object->animation->speed = 0.5f;
            ClearDirection(data);
            func_07A398(object, 15, 0.125f, 0, 1, 0.0f);
            object->time = 0.0f;
            object->step = 0;
        } else {
            func_07A398(object, 7, 0.125f, 0, 1, 0.0f);
            Copy(&data->start, &object->position);
            func_186FB0(object, &data->target, 0, 0);
            object->time = 0.0f;
            object->step = 1;
        }
        break;
    }
    case 7: {
        float distance;

        data->dropped = 0;
        object->flags |= 0x40000;
        if (Facing(object, &target, (Vec2 *)&direction, &distance) < 0.99f) {
            func_07A398(object, 15, 0.125f, 0, 1, 0.0f);
            object->animation->speed = 0.5f;
            object->time = 0.0f;
            object->step = 0;
        } else {
            data->marker = func_182680(object);
            func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
            object->animation->speed = 0.5f;
            object->step = 1;
        }
        break;
    }
    case 8:
        func_07A398(object, 4, 0.125f, 0, 1, 0.0f);
        object->time = 0.0f;
        data->last_attack = object->state;
        break;
    case 9: {
        float distance;

        object->flags |= 0x40000;
        if (Facing(object, &target, (Vec2 *)&direction, &distance) < 0.99f) {
            func_07A398(object, 15, 0.125f, 0, 1, 0.0f);
            object->animation->speed = 0.5f;
            object->time = 0.0f;
            object->step = 0;
        } else {
            data->marker = func_182680(object);
            func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
            object->animation->speed = 1.5f;
            object->step = 1;
        }
        data->dropped = 0;
        break;
    }
    case 10: {
        float distance;

        object->flags |= 0x40000;
        if (Facing(object, &target, (Vec2 *)&direction, &distance) < 0.99f) {
            func_07A398(object, 15, 0.125f, 0, 1, 0.0f);
            object->animation->speed = 0.5f;
            object->time = 0.0f;
            object->step = 0;
        } else {
            func_07A398(object, 17, 0.125f, 0, 1, 0.0f);
            object->step = 1;
        }
        break;
    }
    case 11: {
        Matrix *camera;

        object->step = 0;
        object->time = 0.0f;
        func_1881B8(object);
        camera = func_0011D8() ? func_0011D8() : &D_00206CC0;
        func_001740(0, D_00001370, &D_0038E370, camera, &D_0038E300, -(0.10000001f * STEP));
        func_085740(0);
        break;
    }
    }
    object->state = state;
}
