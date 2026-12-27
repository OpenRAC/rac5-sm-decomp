/* RAC5 role
 * Symbol: func_1AF188
 * Name: UpdateLunaBossJoints
 * Kind: descriptive
 * Subsystem: Enemies / Luna boss
 * Confidence: medium
 * Behavior: Updates the joint rotations of the Luna boss. It turns one part
 *   by three degrees, adds up a phase and tilts another part. In state 2 it
 *   points two mirrored joints at the height of its target, and in state 9
 *   with mode 4 it follows the predicted player position with a damped spring
 *   and turns the aim joint towards it by at most three degrees per call. In
 *   mode 2 the aim joint is reset.
 * Evidence: The file name MOBYS/LunaBoss/LunaBoss.cpp and the class table
 *   place this range in the boss; func_1AEE38 builds the joint rotation for a
 *   direction, func_094418 the joint matrix, func_1B3F30 a followed ground
 *   position and func_1B4C48 the launch direction. What each joint and mode
 *   number is on the model is not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B0620
 */

/* LEVEL_08.REL:0x1B0620 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern "C" {
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Quat rotation;
    char pad_10[0x21];
    unsigned char index;
    char pad_32[0x12];
} Joint;

typedef struct {
    float angle;
    char pad_04[0x0C];
} Track;

typedef struct {
    char pad_000[0x18];
    Quat spin;
    char pad_028[0x34];
    Quat tilt;
    char pad_06C[0x18];
    float phase;
    char pad_088[0x18];
    Joint aim;
    Vec3 anchor;
    Vec2 followed;
    float speed;
    char pad_0FC[6];
    unsigned char following;
    char pad_103[0x11];
    Joint joints[2];
    char pad_19C[0x14];
    Track tracks[3];
    char pad_1E0[0x1E8];
    unsigned char mode;
} Data;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Target;

typedef struct {
    Target *target;
} Config;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[8];
    unsigned char pose;
    unsigned char state;
    unsigned char paused;
    char pad_47;
    void *model;
    char pad_4C[8];
    Config *config;
    Data *data;
} Boss;

extern Vec3 D_00261B08;
extern Vec3 D_00261B28;
extern Vec3 D_0026F558;
extern Quat D_003E7B58;

extern float acosf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_094418(void *model, Matrix *out, int joint);
extern void func_133FA0(Quat *out, Quat *a, Quat *b);
extern void func_134400(Quat *out, Vec3 *axis, float angle);
extern void func_1343C8(Quat *out, Quat *in);
extern void func_1363B8(Matrix *out, Matrix *a, void *b);
extern void func_1AEE38(Quat *out, const Matrix *parent, const Vec3 *direction, int joint);
extern void func_1B3F30(float *position);
extern void func_1B4C48(Vec3 *out, const Vec3 *from, const Vec3 *to);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float length = Sqrt(squared);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float old = Sqrt(squared);
        float scale = length / old;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ const float &Clamp(const float &value, const float &low, const float &high)
{
    if (value < low) {
        return low;
    }
    if (high < value) {
        return high;
    }
    return value;
}

static __inline__ void SetIdentity(Quat *q)
{
    q->w = 1.0f;
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
}

static __inline__ void Follow(Vec2 *followed, float *speed, float x, float y, float rate, float decay)
{
    float dx = followed->x - x;
    float dy = followed->y - y;
    float length = Sqrt(dx * dx + dy * dy);
    float current = (*speed + length * rate) * decay;
    float distance = current + length * decay;

    *speed = current - distance * rate;
    if (distance <= 0.0f) {
        *speed = 0.0f;
        followed->x = x;
        followed->y = y;
    } else {
        float scale = distance / length;

        followed->x = x + dx * scale;
        followed->y = y + dy * scale;
    }
}

static __inline__ void Place(Vec3 *out, const Vec2 *ground)
{
    out->x = ground->x;
    out->z = ground->y;
    out->y = D_0026F558.y;
}

static __inline__ void PointJoint(Boss *boss, Joint *joint, const Vec3 *direction)
{
    Matrix matrix;
    int index = joint->index;

    func_094418(boss->model, &matrix, index);
    func_1AEE38(&joint->rotation, &matrix, direction, index);
}

static __inline__ void GetWorldTurn(Boss *boss, Joint *joint, Quat *out, const Vec3 *direction)
{
    Matrix local;
    Matrix world;
    int index = joint->index;

    func_094418(boss->model, &local, index);
    func_1363B8(&world, &local, boss);
    func_1AEE38(out, &world, direction, index);
}

void func_1AF188(Boss *boss)
{
    Data *data = boss->data;
    Config *config = boss->config;
    Quat step;
    unsigned int i;

    func_134400(&step, &D_00261B08, (0.05235988274216652f * STEP));
    func_133FA0(&data->spin, &data->spin, &step);
    for (i = 0; i < 2; i++) {
        data->phase += data->tracks[i].angle;
    }
    if (boss->state == 3 || boss->state == 4) {
        data->tilt = D_003E7B58;
    } else {
        func_134400(&data->tilt, &D_00261B28, data->tracks[i].angle);
    }
    if (boss->state == 2 && boss->paused == 0) {
        float rise = config->target->position.y - boss->position.y;
        Joint *joints = data->joints;
        Vec3 direction;

        direction.x = -0.75f;
        direction.y = rise;
        direction.z = 10.0f;
        Normalize(&direction);
        PointJoint(boss, &joints[0], &direction);
        direction.x = -direction.x;
        PointJoint(boss, &joints[1], &direction);
    }
    if (boss->state == 9 && data->mode == 4) {
        Joint *aim = &data->aim;

        if (data->following) {
            float rate = 0.24f;
            Vec2 goal;

            func_1B3F30(&goal.x);
            Follow(&data->followed, &data->speed, goal.x, goal.y, rate, 0.8187307715415955f);
        } else {
            func_1B3F30(&data->followed.x);
            data->speed = 0.0f;
            data->following = 1;
        }

        Vec3 position;
        Vec3 direction;
        Quat rotation;
        Quat inverse;

        Place(&position, &data->followed);
        func_1B4C48(&direction, &data->anchor, &position);
        GetWorldTurn(boss, aim, &rotation, &direction);
        func_1343C8(&inverse, &aim->rotation);
        func_133FA0(&rotation, &rotation, &inverse);
        if (rotation.w < 0.999f) {
            float angle = Clamp(acosf(Clamp(rotation.w, -1.0f, 1.0f)), -(0.05235988274216652f * STEP), (0.05235988274216652f * STEP));

            SetLength((Vec3 *)&rotation, sinf(angle));
            rotation.w = cosf(angle);
            func_133FA0(&aim->rotation, &rotation, &aim->rotation);
        }
    } else if (data->mode == 2) {
        SetIdentity(&data->aim.rotation);
    }
}

}
