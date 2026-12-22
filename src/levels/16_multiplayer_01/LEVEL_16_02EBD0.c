/* RAC5 role
 * Symbol: func_02EBD0
 * Name: StepTowardGoal
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Sends an actor straight toward its stored goal. When the move
 *   has a context and func_17D878 finds another point for the current
 *   position, that point is used as goal for one movement step and the
 *   function returns 0. Otherwise it tests a point up to 0.2 ahead: with
 *   nothing in the way it turns the actor and returns 1, and with result 2 it
 *   also accepts a free goal. If the way is blocked it either turns the actor,
 *   when it is farther than 0.2 away and not yet facing the goal, or starts
 *   the given animation, and returns 0.
 * Evidence: func_02F730 and func_02E890 are the accepted probe helpers,
 *   func_013260 turns the actor with two damped rates and func_06FCA8 starts
 *   an animation. What the context at 0x18 represents is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x02EBD0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x02EBD0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Vec2 {
    float x, z;
} Vec2;

typedef struct Move {
    Vec2 goal_00;
    float x_rate_08;
    float z_rate_0C;
    char pad_10[8];
    void *context_18;
} Move;

typedef struct Object {
    char pad_00[0x20];
    Vec3 forward_20;
    float pad_2C;
    Vec4 position_30;
} Object;

typedef struct Tuning {
    char pad_00[0xC];
    float spring_0C[1];
} Tuning;

extern float sqrtf(float x);
extern int func_17D878(void *context, Vec4 *point);
extern int func_02DF88(float amount, Move *move, Object *object, Tuning *tuning, unsigned int flags);
extern int func_02F730(Move *move, Vec3 *point);
extern void func_013260(Object *object, float *x_rate, float *z_rate, Vec4 *target, float *spring);
extern int func_02E890(Move *move, Vec4 *point, int check, float radius);
extern int func_06FDC0(Object *object);
extern void func_06FCA8(Object *object, unsigned int index, float blend, int start, int loop, float rate);

static __inline__ void Copy(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec3 *out, Vec4 *position, Vec4 *direction, float k)
{
    Set(out, position->x + direction->x * k, position->y + direction->y * k, position->z + direction->z * k);
}

static __inline__ void FlatDifference(Vec4 *out, Vec2 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float SetFlatLength(Vec4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static __inline__ float Dot(Vec3 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float *Min(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ int FindDetour(void *context, Object *object, Vec4 *point)
{
    int found = (int)context;

    if (context != 0) {
        Copy(point, &object->position_30);
        found = func_17D878(context, point);
    }
    return found;
}

int func_02EBD0(float facing, Move *move, Object *object, Tuning *tuning, int animation)
{
    Vec4 v;
    Vec2 saved;
    Vec3 probe;
    Vec4 goal;
    float distance;
    float step;
    float length;
    int result;

    if (FindDetour(move->context_18, object, &v)) {
        saved.x = move->goal_00.x;
        saved.z = move->goal_00.z;
        move->goal_00.x = v.x;
        move->goal_00.z = v.z;
        func_02DF88(0.2f, move, object, tuning, 0);
        move->goal_00.x = saved.x;
        move->goal_00.z = saved.z;
        return 0;
    }
    FlatDifference(&v, &move->goal_00, &object->position_30);
    length = SetFlatLength(&v, 1.0f);
    goal.x = move->goal_00.x;
    goal.z = move->goal_00.z;
    goal.y = object->position_30.y;
    goal.w = 1.0f;
    distance = length;
    v.y = 0.0f;
    step = 0.2f;
    AddScaled(&probe, &object->position_30, &v, *Min(&distance, &step));
    result = func_02F730(move, &probe);
    if (result == 0) {
        func_013260(object, &move->x_rate_08, &move->z_rate_0C, &v, tuning->spring_0C);
        return 1;
    }
    if (result == 2 && func_02E890(move, &goal, 0, 0.75f) != 0)
        return 1;
    if (func_06FDC0(object) != animation) {
        if (distance > 0.2f && Dot(&object->forward_20, &v) < facing)
            func_013260(object, &move->x_rate_08, &move->z_rate_0C, &v, tuning->spring_0C);
        else
            func_06FCA8(object, animation, 0.15f, 0, 1, 0.0f);
    }
    return 0;
}
