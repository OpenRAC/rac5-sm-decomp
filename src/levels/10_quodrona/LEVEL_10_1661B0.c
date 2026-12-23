/* RAC5 role
 * Symbol: func_1661B0
 * Name: ChooseNextBossState
 * Kind: inferred
 * Subsystem: Boss / Behavior state
 * Confidence: medium
 * Behavior: Tests whether the current state of the actor is over and
 *   requests the next one. The tests use a timer, the end of the running
 *   animation, the direction and distance from the actor to the global
 *   reference point, a trigger zone, and two values of the state record. In
 *   the states that track the point, func_167540 may react first and then
 *   nothing else is requested.
 * Evidence: func_165CA0 is the state change of this class, func_1673D0 is
 *   the accepted choice by distance with the same limits, func_07D0E8 is used
 *   as the test for a finished animation and func_084D08 tests a point in a
 *   volume. That the actor is a boss is inferred from its attack and dodge
 *   timers; the names of the twelve states are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1661B0; one complete USA placement
 */

/* LEVEL_10.REL:0x1661B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Zone Zone;

typedef struct {
    char pad_00[0x2C];
    Zone *zone;
} Settings;

typedef struct {
    char pad_000[0x104];
    float charge_time;
    float dodge_time;
    float health;
} State;

typedef struct {
    char pad_00[0x20];
    Vec4 forward;
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *record;
    char pad_5C[0x14];
    float timer;
} Object;

extern float sqrtf(float x);
extern void func_019938(Vec4 *out);
extern float func_019988(Vec4 *out);
extern int func_07D0E8(Object *object, int index);
extern int func_084D08(Zone *zone, Vec4 *point);
extern void func_165CA0(Object *object, int state);
extern int func_1673D0(Object *object);
extern int func_167540(Object *object, float distance, Vec4 *direction);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec4 *d, const Vec3 *b)
{
    d->x -= b->x;
    d->y -= b->y;
    d->z -= b->z;
}

static __inline__ float Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float GetDirection(Vec4 *out, const Vec3 *position)
{
    func_019938(out);
    Subtract(out, position);
    return Normalize(out);
}

void func_1661B0(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->record;
    Vec4 direction;

    switch (object->state) {
    case 0:
        func_165CA0(object, 1);
        break;
    case 1:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            func_165CA0(object, 2);
        break;
    case 2:
        func_019938(&direction);
        if (func_084D08(settings->zone, &direction) && !func_1673D0(object)) {
            if (state->charge_time <= 0.0f && state->health > 0.75f)
                func_165CA0(object, 3);
        }
        break;
    case 3: {
        float distance = GetDirection(&direction, &object->position);

        if (!func_167540(object, distance, &direction)) {
            if (func_07D0E8(object, 0))
                func_165CA0(object, 4);
        }
        break;
    }
    case 4: {
        float distance = GetDirection(&direction, &object->position);

        if (distance > 5.0f) {
            func_165CA0(object, 7);
        } else {
            object->timer -= 1.0f;
            if (object->timer <= 0.0f)
                func_165CA0(object, 5);
        }
        break;
    }
    case 5:
    case 8: {
        float distance = GetDirection(&direction, &object->position);

        if (!func_167540(object, distance, &direction)) {
            if (func_07D0E8(object, 0))
                func_165CA0(object, 2);
        }
        break;
    }
    case 7: {
        float distance = GetDirection(&direction, &object->position);

        if (!func_167540(object, distance, &direction)) {
            if (distance < 5.0f)
                func_165CA0(object, 8);
        }
        break;
    }
    case 6: {
        float distance = GetDirection(&direction, &object->position);

        if (!func_167540(object, distance, &direction)) {
            if (distance > 5.0f) {
                func_165CA0(object, 8);
            } else if (distance > 4.0f) {
                func_019988(&direction);
                if (direction.x * object->forward.x + direction.z * object->forward.z < 0.5f)
                    func_165CA0(object, 8);
            }
        }
        break;
    }
    case 9:
    case 10:
        if (func_07D0E8(object, 0))
            func_165CA0(object, 2);
        break;
    case 11:
        if (func_07D0E8(object, 0))
            func_165CA0(object, 12);
        break;
    }
}
