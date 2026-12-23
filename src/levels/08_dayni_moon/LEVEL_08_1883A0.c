/* RAC5 role
 * Symbol: func_1883A0
 * Name: SawTorsoContact
 * Kind: descriptive
 * Subsystem: Moby classes / EnemySawTorso
 * Confidence: medium
 * Behavior: Contact callback of the saw enemy. While it touches something
 *   and the saw is out and high enough, func_20D6E8 is called with the touched
 *   object. A touch ends state 4; without a touch the enemy goes to state 1
 *   for 15 time units, or to state 0 when it moves backwards. The push is then
 *   split into the part along the facing, which changes the speed, and the
 *   rest, which is added to the sliding direction and length.
 * Evidence: LEVEL_04:0x17CFD8 stores this function in the second field of a
 *   callback record, as it is done for the push callback at LEVEL_04:0x166208,
 *   which has the same vector steps. That func_20D6E8 does the damage is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1883A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1883A0 */
/* LEVEL_04.REL:0x17CCB0 -- contact callback of a saw enemy: harms what the saw touches, chooses the next state and adds the push to the motion. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    char pad00[8];
    float height;
} Settings;

typedef struct {
    float speed;
    char pad04[8];
    float push;
    Vec2 direction;
    char pad18[0x26];
    unsigned char saw_state;
} State;

typedef struct Object Object;

typedef struct {
    Object *target;
} Config;

struct Object {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[0x19];
    unsigned char state;
    char pad46[2];
    Settings *settings;
    char pad4C[8];
    Config *config;
    State *data;
    char pad5C[0x14];
    float timer;
};

extern struct {
    float value;
} D_00279148;

extern float sqrtf(float x);
extern void func_20D6E8(Object *object, Object *owner, Object *other, const Vec2 *point, float amount);

static inline long IsSawOut(Object *object, State *data)
{
    unsigned char out = data->saw_state == 3 && object->settings->height >= D_00279148.value;

    return out;
}

static inline float Dot(const Vec3 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void AddForward(Vec2 *out, const Vec2 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static inline void AddScaled(Vec2 *out, const Vec2 *a, const Vec2 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Scale(Vec2 *out, const Vec2 *in, float scale)
{
    out->x = scale * in->x;
    out->z = scale * in->z;
}

static inline float SetLength(Vec2 *vector, float length)
{
    float value = vector->x * vector->x + vector->z * vector->z;
    float old;

    if (value < 2.384185791015625e-07f) {
        return 0.0f;
    }
    old = Sqrt(value);
    value = length / old;
    Scale(vector, vector, value);
    return old;
}

static inline void Normalize(Vec2 *vector, float *length)
{
    *length = SetLength(vector, 1.0f);
}

void func_1883A0(Object *object, Object *other, const Vec2 *delta, const Vec2 *point, int touching)
{
    Config *config = object->config;
    State *data = object->data;
    Vec2 side;
    float along;

    if (touching && IsSawOut(object, data) && object->state != 3) {
        func_20D6E8(object, config->target, other, point, 1.0f);
    }
    if (touching) {
        if (object->state == 4) {
            object->state = 0;
        }
    } else if (object->state != 3) {
        if (data->speed < 0.0f) {
            object->state = 0;
        } else {
            object->state = 1;
            object->timer = 15.0f;
        }
    }
    along = Dot(&object->forward, delta);
    data->speed += along;
    AddForward(&side, delta, &object->forward, -along);
    AddScaled(&data->direction, &side, &data->direction, data->push);
    Normalize(&data->direction, &data->push);
}
