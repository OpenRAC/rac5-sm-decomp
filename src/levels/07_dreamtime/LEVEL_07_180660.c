/* RAC5 role
 * Symbol: func_180660
 * Name: FlyingCar::update
 * Kind: recovered
 * Subsystem: Dreamtime / Flying car
 * Confidence: high
 * Behavior: Per-frame update of a flying car. By mode the car stands still,
 *   follows a path directly, follows a path behind a moving point, circles
 *   around a center on a tilted axis, or flies along a line and starts again
 *   at its origin. Each mode gives a heading and a progress from 0 to 1. The
 *   function then turns the body toward the heading, fades its color with the
 *   progress, applies the configured scale and calls the effect and the impact
 *   step when their flags are set.
 * Evidence: config/levels/class_callbacks.tsv gives FlyingCar update at
 *   LEVEL_07 0x180660. func_0150D8 and func_015568 move a position along a
 *   path, func_17F0C8 places the car at an end of the path, func_0166E0 is the
 *   spring turn of a matrix, and func_017718 writes the color from the ratio
 *   and the fade width. The purpose of func_17F430 and the names of the state
 *   fields are inferred from their use.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x180660; one complete USA placement
 */

/* LEVEL_07.REL:0x180660 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix4;

typedef struct Path Path;

typedef struct {
    Path *path;
    float speed;
    float length;
    float turn_speed;
    float sway[3];
    unsigned char reverse;
    unsigned char keep_end;
    unsigned char effect;
    char pad1F[0x50 - 0x1F];
    float fade;
    char pad54[0x88 - 0x54];
    float scale;
} Config;

typedef struct {
    Vec3 follow;
    float phase;
    Vec3 turn;
    float turn_rate;
    Vec3 origin;
    float turn_time;
    Vec3 position;
    float angle;
    Vec3 velocity;
    float start_angle;
    Vec3 axis;
    char pad5C[4];
    int triggered;
    int cursor;
} State;

typedef struct {
    Matrix4 matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    Config *config;
    State *state;
    char pad5C[0x68 - 0x5C];
    unsigned int color;
} Object;

extern const Vec3 D_0022CBA8;

extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);
extern float fmodf(float x, float y);
extern int func_0150D8(Vec3 *position, Path *path, int *cursor, int forward, Vec3 *direction, float *ratio, float distance);
extern int func_015568(Vec3 *position, Vec3 *follow, Path *path, int *cursor, int forward, float *ratio, float distance,
                       float scale);
extern void func_0166E0(Object *object, Vec3 *direction, Vec3 *turn, float *turn_rate, float *turn_time, float *sway,
                        float turn_speed);
extern void func_017718(unsigned int *color, float ratio, float fade);
extern void func_128E80(Vec3 *out, const Matrix4 *matrix, const Vec3 *vector);
extern void func_12BC98(Object *out, Object *object, int flags, float x, float y, float z);
extern void func_17EC48(Object *object);
extern void func_17EE78(Object *object);
extern void func_17F0C8(Object *object, Vec3 *direction, float *ratio);
extern void func_17F430(Object *object);
extern int func_181130(Object *object, int kind, int type, Vec4 *position, Vec4 *direction, Object *source, float damage);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void ScaleBy(Vec3 *vector, float scale)
{
    vector->x *= scale;
    vector->y *= scale;
    vector->z *= scale;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetLength(Vec3 *out, const Vec3 *a, float length)
{
    float square = Dot(a, a);

    if (!(square < 2.3841858e-07f)) {
        float scale = length / Sqrt(square);

        Scale(out, scale, a);
    }
}

static __inline__ void ResizeTo(Vec3 *vector, float length)
{
    float square = Dot(vector, vector);

    if (!(square < 2.3841858e-07f)) {
        float scale = length / Sqrt(square);

        ScaleBy(vector, scale);
    }
}

static __inline__ void Normalize(Vec3 *vector)
{
    float square = Dot(vector, vector);

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / Sqrt(square);

        ScaleBy(vector, scale);
    }
}

static __inline__ void ScaleToLength(Vec3 *out, const Vec3 *a, float length)
{
    float scale = length / Sqrt(Dot(a, a));

    Scale(out, scale, a);
}

static __inline__ float WrapAngle(float angle)
{
    float wrapped = fmodf(angle, 6.2831855f);

    if (wrapped < -3.1415927f)
        wrapped += 6.2831855f;
    else if (wrapped >= 3.1415927f)
        wrapped -= 6.2831855f;
    return wrapped;
}

void func_180660(Object *object)
{
    Vec3 direction;
    float ratio = 0.5f;
    Config *config = object->config;
    Path *path = config->path;
    State *state = object->state;

    switch (object->mode) {
    case 0:
        Copy(&direction, (Vec3 *)&object->matrix.forward);
        break;
    case 1:
        if (path != 0) {
            if (func_0150D8(&state->position, path, &state->cursor, !config->reverse, &direction, &ratio,
                            config->speed * (1.0f / 30.0f))
                && !config->keep_end)
                func_17F0C8(object, &direction, &ratio);
        } else {
            object->mode = 0;
        }
        break;
    case 2:
        if (path != 0) {
            if (func_015568(&state->position, &state->follow, path, &state->cursor, !config->reverse, &ratio,
                            config->speed * (1.0f / 30.0f) * 0.9f, 1.1111112f)
                && !config->keep_end) {
                func_17F0C8(object, &direction, &ratio);
                SetLength(&state->follow, &direction, config->speed * (1.0f / 30.0f));
                Add(&state->follow, &state->follow, &state->position);
            } else {
                Subtract(&direction, &state->follow, &state->position);
                Normalize(&direction);
            }
        } else {
            object->mode = 0;
        }
        break;
    case 3: {
        {
            Matrix4 frame;
            float heading;
            float turned;

            Copy((Vec3 *)&frame.up, &state->axis);
            Copy((Vec3 *)&frame.right, &D_0022CBA8);
            Cross(&frame.forward, &frame.right, &frame.up);
            Normalize((Vec3 *)&frame.up);
            Cross(&frame.right, &frame.up, &frame.forward);
            Copy((Vec3 *)&frame.position, &state->origin);
            state->position.y = 0.0f;
            state->position.x = config->length * sinf(state->angle);
            state->position.z = config->length * cosf(state->angle);
            func_128E80(&state->position, &frame, &state->position);
            if (config->reverse) {
                state->angle -= config->speed * 3.1415927f / 180.0f * (1.0f / 30.0f);
                heading = state->angle - 1.5707964f;
            } else {
                state->angle += config->speed * 3.1415927f / 180.0f * (1.0f / 30.0f);
                heading = state->angle + 1.5707964f;
            }
            state->angle = WrapAngle(state->angle);
            heading = WrapAngle(heading);
            direction.x = sinf(heading);
            direction.z = cosf(heading);
            direction.y = 0.0f;
            frame.position.x = 0.0f;
            frame.position.y = 0.0f;
            frame.position.z = 0.0f;
            frame.position.w = 0.0f;
            func_128E80(&direction, &frame, &direction);
            turned = fmodf(state->angle + 6.2831855f - state->start_angle, 6.2831855f);
            if (turned < 0.0f)
                turned += 6.2831855f;
            ratio = turned / 6.2831855f;
        }
        break;
    }
    case 4:
        ResizeTo(&state->velocity, config->speed * (1.0f / 30.0f));
        if (config->reverse) {
            Subtract(&state->position, &state->position, &state->velocity);
            state->phase -= config->speed * (1.0f / 30.0f) / config->length;
            if (state->phase <= 0.0f) {
                state->phase = 1.0f;
                {
                    Vec3 offset;

                    ScaleToLength(&offset, &state->velocity, config->length);
                    Add(&state->position, &state->origin, &offset);
                }
            }
            ScaleToLength(&direction, &state->velocity, -1.0f);
        } else {
            Add(&state->position, &state->position, &state->velocity);
            state->phase += config->speed * (1.0f / 30.0f) / config->length;
            if (state->phase >= 1.0f) {
                state->phase = 0.0f;
                Copy(&state->position, &state->origin);
            }
            ScaleToLength(&direction, &state->velocity, 1.0f);
            direction.x += 0.01f;
        }
        ratio = state->phase;
        break;
    }
    func_17EE78(object);
    func_17EC48(object);
    func_017718(&object->color, ratio, config->fade);
    func_0166E0(object, &direction, &state->turn, &state->turn_rate, &state->turn_time, config->sway, config->turn_speed);
    func_12BC98(object, object, 0, config->scale, config->scale, config->scale);
    if (config->effect)
        func_17F430(object);
    if (state->triggered)
        func_181130(object, 1, 3, &object->matrix.position, &object->matrix.forward, object, 1.0f);
}
