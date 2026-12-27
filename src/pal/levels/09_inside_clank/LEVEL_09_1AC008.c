/* RAC5 role
 * Symbol: func_1AC008
 * Name: UpdateLinkedActorRemoval
 * Kind: inferred
 * Subsystem: Actor / Animation hook
 * Confidence: medium
 * Behavior: Animation hook of an actor that carries a linked actor. Between
 *   1.17 and 1.57 seconds the linked actor follows the movement of joint 0x38.
 *   Afterwards it is pulled to a fixed point, turned by a small angle each
 *   call and lowered. From 2.33 to 2.47 seconds it shrinks to a fifth, then it
 *   is hidden and an event is sent at its position. The saved hook runs at the
 *   end.
 * Evidence: func_079528 returns the animation time, func_079A88 reads a
 *   joint position, func_11EF40 transforms the constant point D_002111D0 and
 *   func_0EB810 takes an effect index and a position. The bit 0x20 of the
 *   flags stops all later updates. The actors themselves are not identified.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1AD4B0
 */

/* LEVEL_09.REL:0x1AD4B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat3 {
    float cells[3][3];
} Mat3;

typedef struct Actor Actor;

typedef struct Data {
    char pad00[0x78];
    Vec3 joint;
    float anchor_x;
    float anchor_z;
    float drop;
    char pad90[4];
    void (*hook)(Actor *actor);
    unsigned char started;
} Data;

struct Actor {
    Vec4 row[3];
    Vec4 pos;
    char pad40[0x18];
    Data *data;
    char pad5C[8];
    unsigned int flags;
};

extern struct {
    Actor *actor;
} D_001F2B74;
extern Vec3 D_002111D0;

extern float sqrtf(float x);
extern float func_079528(void *actor);
extern void func_079A88(void *actor, float *out, int joint);
extern void func_0EB810(unsigned int index, float *position);
extern void func_11D500(Mat3 *out, float angle);
extern void func_11E2A8(Vec4 *out, Vec4 *a, Mat3 *b);
extern void func_11EF40(Vec3 *out, Vec4 *matrix, Vec3 *in);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void AddScaled(Vec4 *out, Vec4 *axis, float k)
{
    out->x += axis->x * k;
    out->y += axis->y * k;
    out->z += axis->z * k;
}

static inline void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.3841858e-07f)
        return;
    square = Sqrt(square);
    k = length / square;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

void func_1AC008(Actor *actor)
{
    Actor *linked = D_001F2B74.actor;
    Data *data;
    Vec3 point;
    float time;

    if (linked == 0)
        return;
    data = linked->data;
    if (!(linked->flags & 0x20)) {
        time = func_079528(actor);
        if (time >= 1.1666666f && time <= 1.5666667f) {
            func_079A88(actor, &point.x, 0x38);
            if (!data->started) {
                Copy(&data->joint, &point);
                data->started = 1;
            } else {
                float dx = point.x - data->joint.x;
                float dy = point.y - data->joint.y;
                float dz = point.z - data->joint.z;

                AddScaled(&D_001F2B74.actor->pos, &actor->row[1], dy);
                AddScaled(&D_001F2B74.actor->pos, &actor->row[2], dz);
                AddScaled(&D_001F2B74.actor->pos, &actor->row[0], dx);
                Copy(&data->joint, &point);
            }
            data->anchor_x = D_001F2B74.actor->pos.x;
            data->anchor_z = D_001F2B74.actor->pos.z;
            data->drop = 0.108f;
        } else if (time > 1.5666667f) {
            Mat3 spin;
            float k;

            func_11EF40(&point, actor->row, &D_002111D0);
            k = (2.4666667f - time) / 0.9f;
            D_001F2B74.actor->pos.x = (data->anchor_x - point.x) * k + point.x;
            D_001F2B74.actor->pos.z = (data->anchor_z - point.z) * k + point.z;
            func_11D500(&spin, (2.0f * STEP));
            func_11E2A8(D_001F2B74.actor->row, D_001F2B74.actor->row, &spin);
            AddScaled(&D_001F2B74.actor->pos, &actor->row[1], data->drop);
            data->drop -= 0.0011538692f;
        }
        if (time >= 2.3333333f && time < 2.4666667f) {
            float k = (2.4666667f - time) / 0.13333344f;
            float length;

            if (k > 1.0f)
                k = 1.0f;
            if (k < 0.0f)
                k = 0.0f;
            length = k * 0.8f + 0.2f;
            SetLength(&D_001F2B74.actor->row[0], length);
            SetLength(&D_001F2B74.actor->row[1], length);
            SetLength(&D_001F2B74.actor->row[2], length);
        } else if (time >= 2.4666667f) {
            D_001F2B74.actor->flags |= 0x20;
            func_0EB810(14, &D_001F2B74.actor->pos.x);
        }
    }
    data->hook(actor);
}
