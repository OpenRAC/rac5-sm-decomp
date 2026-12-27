/* RAC5 role
 * Symbol: func_00A760
 * Name: UpdateFollowCamera
 * Kind: descriptive
 * Subsystem: Core / Camera
 * Confidence: high
 * Behavior: Runs one step of the camera held in D_00237DD4. It moves four
 *   scalar springs and one vector spring toward their targets, works out the
 *   pitch from the offset to the look point and the yaw from the smoothed aim
 *   point, wraps the yaw to half a turn and rebuilds the camera axes from both
 *   angles.
 * Evidence: Every spring uses the same value, speed and target record with a
 *   stiffness constant and a decay factor from D_0027ADC8 to D_0027ADD8.
 *   func_138060 rotates points into the camera frame, asinf and atan2f give
 *   the angles, and func_138660 rebuilds the right and up vectors. The purpose
 *   of the single springs is read from how they shift the aim point.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x00A7B8
 */

/* LEVEL_08.REL:0x00A7B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 row[3];
} Mat3;

typedef struct {
    Vec3 right;
    float w_0C;
    Vec3 up;
    float w_1C;
    Vec3 forward;
    float w_2C;
    Vec3 pos;
    float w_3C;
} Mat4;

typedef struct {
    float value;
    float speed;
    float target;
} Spring;

typedef struct {
    Vec3 value;
    float speed;
    Vec3 target;
} VectorSpring;

typedef struct {
    Mat4 matrix_00;
    char pad_40[0x14];
    Mat3 frame_54;
    char pad_78[0xF4];
    Vec3 anchor_16C;
    char pad_178[0x80];
    Spring height_1F8;
    Spring side_204;
    Spring depth_210;
    char pad_21C[8];
    float yaw_224;
    Spring blend_228;
    VectorSpring focus_234;
    char pad_250[0xA0];
    Vec3 look_2F0;
} Camera;

extern struct {
    Camera *camera;
} D_00237DD4;
extern float D_0027ADC8;
extern float D_0027ADCC;
extern float D_0027ADD0;
extern float D_0027ADD4;
extern float D_0027ADD8;

extern float sqrtf(float x);
extern float asinf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);
extern void func_138060(Vec3 *out, Mat3 *m, Vec3 *v, int flag);
extern void func_136E98(Vec3 *out, Mat3 *m, Vec3 *v);
extern void func_138660(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *world_up);

static __inline__ void AddScaled(Vec3 *o, Vec3 *a, Vec3 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Blend(Vec3 *o, Vec3 *a, Vec3 *b, float t)
{
    float s = 1.0f - t;

    o->x = a->x * s + b->x * t;
    o->y = a->y * s + b->y * t;
    o->z = a->z * s + b->z * t;
}

static __inline__ void Copy(Vec3 *o, Vec3 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* One step of a critically damped spring. */
static __inline__ void StepSpring(float *value, float *speed, float target, float stiffness, float decay)
{
    float delta = *value - target;
    float pull = (*speed + delta * stiffness) * decay;
    float next = pull + delta * decay;

    *value = next + target;
    *speed = pull - next * stiffness;
}

static __inline__ void MoveSpring(Spring *s, float stiffness, float decay)
{
    StepSpring(&s->value, &s->speed, s->target, stiffness, decay);
}

static __inline__ void MoveVectorSpring(Vec3 *value, float *speed, Vec3 *target, float stiffness, float decay)
{
    float tx = target->x;
    float ty = target->y;
    float tz = target->z;
    float dx = value->x - tx;
    float dy = value->y - ty;
    float dz = value->z - tz;
    float length = Sqrt(dx * dx + dy * dy + dz * dz);
    float pull = (*speed + length * stiffness) * decay;
    float next = pull + length * decay;

    *speed = pull - next * stiffness;
    if (next <= 0.0f) {
        *speed = 0.0f;
        value->x = tx;
        value->y = ty;
        value->z = tz;
    } else {
        float k = next / length;

        value->x = tx + dx * k;
        value->y = ty + dy * k;
        value->z = tz + dz * k;
    }
}

static __inline__ void MoveFocus(Vec3 *target, float decay)
{
    D_00237DD4.camera->focus_234.target = *target;
    MoveVectorSpring(&D_00237DD4.camera->focus_234.value, &D_00237DD4.camera->focus_234.speed,
                     &D_00237DD4.camera->focus_234.target, (1.3333334f * STEP), decay);
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static __inline__ float SineFromCosine(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void SetAxes(Mat4 *m, Vec3 *forward, Vec3 *world_up)
{
    func_138660(&m->right, &m->up, forward, world_up);
    Copy(&m->forward, forward);
}

void func_00A760(void)
{
    Vec3 target;
    Vec3 offset;
    Vec3 aim;
    Vec3 point;
    Vec3 line;
    Vec3 local;
    Vec3 forward;
    Vec3 *look;
    float length;
    float pitch;
    float side;
    float depth;
    float yaw;
    float yaw_cos;
    float yaw_sin;
    float pitch_cos;
    float pitch_sin;

    look = &D_00237DD4.camera->look_2F0;
    AddScaled(&target, &D_00237DD4.camera->anchor_16C, &D_00237DD4.camera->frame_54.row[1], 0.3f);
    MoveSpring(&D_00237DD4.camera->height_1F8, (0.5f * STEP), D_0027ADC8);
    if (D_00237DD4.camera->side_204.target == 0.0f) {
        MoveSpring(&D_00237DD4.camera->side_204, (1.0f / 25), D_0027ADD0);
    } else {
        MoveSpring(&D_00237DD4.camera->side_204, (0.16666667f * STEP), D_0027ADCC);
    }
    MoveSpring(&D_00237DD4.camera->depth_210, (0.16666667f * STEP), D_0027ADCC);
    Sub(&offset, look, &D_00237DD4.camera->matrix_00.pos);
    func_138060(&offset, &D_00237DD4.camera->frame_54, &offset, 0);
    offset.y += D_00237DD4.camera->height_1F8.value - 0.3f;
    length = Length(&offset);
    if (length > 0.001f) {
        pitch = -asinf(offset.y / length);
    } else {
        pitch = 0.0f;
    }
    MoveFocus(&target, D_0027ADD8);
    MoveSpring(&D_00237DD4.camera->blend_228, 0.32f, D_0027ADD4);
    Blend(&aim, &D_00237DD4.camera->focus_234.value, look, D_00237DD4.camera->blend_228.value);
    side = D_00237DD4.camera->side_204.value * 0.25f;
    depth = D_00237DD4.camera->depth_210.value * 0.25f;
    AddScaled(&point, &aim, &D_00237DD4.camera->matrix_00.right, side);
    AddScaled(&point, &point, &D_00237DD4.camera->matrix_00.forward, depth);
    Sub(&line, &point, &D_00237DD4.camera->matrix_00.pos);
    func_138060(&line, &D_00237DD4.camera->frame_54, &line, 0);
    D_00237DD4.camera->yaw_224 = atan2f(-line.z, -line.x);
    yaw = WrapAngle(-1.5707964f - D_00237DD4.camera->yaw_224);
    yaw_cos = cosf(yaw);
    yaw_sin = SineFromCosine(yaw, yaw_cos);
    pitch_cos = cosf(pitch);
    pitch_sin = SineFromCosine(pitch, pitch_cos);
    local.x = pitch_cos * yaw_sin;
    local.y = -pitch_sin;
    local.z = pitch_cos * yaw_cos;
    func_136E98(&forward, &D_00237DD4.camera->frame_54, &local);
    SetAxes(&D_00237DD4.camera->matrix_00, &forward, &D_00237DD4.camera->frame_54.row[1]);
}
