/* LEVEL_08.REL [0x1AF188, 0x1AF74C), USA.
 * GNU EE divpad links 1456/1476 bytes, 319 differing words from entry.
 * The two-joint adjustment and the later aim joint use separate fields.
 * Reopen with the shared stack work areas and the original angle clamp
 * and floating-point lifetimes. Named math call sites still differ.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    float entries[4][4];
} Matrix4;

typedef struct {
    Quat rotation;
    char reserved_10[0x21];
    unsigned char index;
    char reserved_32[0x12];
} Joint;

typedef struct {
    char reserved[0x18];
    Quat turn;
    char reserved_28[0x34];
    Quat tilt;
    char reserved_6c[0x18];
    float phase;
    char reserved_88[0x18];
    Joint aim;
    Vec3 anchor;
    float target[2];
    float velocity;
    char reserved_fc[6];
    unsigned char tracking;
    char reserved_103[0x11];
    Joint joints[2];
    char reserved_19c[0x14];
    Quat motion[2];
    char reserved_1d0[0x1f8];
    unsigned char mode;
} CallbackState;

typedef struct Moby Moby;

typedef struct {
    Moby *target;
} Owner;

struct Moby {
    Matrix4 transform;
    char reserved_40[4];
    unsigned char pose;
    unsigned char state;
    unsigned char flags;
    char reserved_47;
    void *descriptor;
    char reserved_4c[8];
    Owner *owner;
    CallbackState *data;
};

extern const Vec3 D_00261B08;
extern const Vec3 D_00261B28;
extern Quat D_003E7B58;
extern float D_0026F55C;

extern void func_134400(Quat *out, const Vec3 *axis, float angle);
extern void func_133FA0(Quat *out, Quat *left, Quat *right);
extern void func_094418(void *descriptor, Matrix4 *out, unsigned int joint);
extern void func_1AEE38(Quat *out, Matrix4 *matrix, Vec3 *direction, unsigned int joint);
extern void func_1B3F30(float *position);
extern void func_1B4C48(Vec3 *out, Vec3 *anchor, Vec3 *position);
extern void func_1363B8(Matrix4 *out, const Matrix4 *left, const Matrix4 *right);
extern void func_1343C8(Quat *out, Quat *in);
extern float acosf(float x);
extern float sinf(float x);
extern float cosf(float x);

static __inline__ float lengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale(Vec3 *v, float factor)
{
    v->x *= factor;
    v->z *= factor;
    v->y *= factor;
}

static __inline__ float clamp(float value, float minimum, float maximum)
{
    if (value < minimum)
        return minimum;
    if (value > maximum)
        return maximum;
    return value;
}

void func_1AF188(Moby *moby)
{
    CallbackState *data = moby->data;
    Owner *owner = moby->owner;
    Quat step;
    unsigned int i;
    const float smallLength = 0.0000002384185791015625f;
    const float maxTurn = 0.05235988274216652f;

    func_134400(&step, &D_00261B08, maxTurn);
    func_133FA0(&data->turn, &data->turn, &step);
    for (i = 0; i < 2; ++i)
        data->phase += data->motion[i].x;

    if ((unsigned int)(moby->state - 3) < 2)
        data->tilt = D_003E7B58;
    else
        func_134400(&data->tilt, &D_00261B28, data->motion[moby->pose].x);

    if (moby->state == 2 && moby->flags == 0) {
        Vec3 direction;
        Matrix4 matrix;
        float norm;
        unsigned int joint;

        direction.x = -0.75f;
        direction.y = owner->target->transform.entries[3][1] - moby->transform.entries[3][1];
        direction.z = 10.0f;
        norm = direction.y * direction.y + 0.5625f + 100.0f;
        if (!(norm < smallLength))
            scale(&direction, 1.0f / __builtin_sqrtf(norm));

        joint = data->joints[0].index;
        func_094418(moby->descriptor, &matrix, joint);
        func_1AEE38(&data->joints[0].rotation, &matrix, &direction, joint);
        direction.x = -direction.x;
        joint = data->joints[1].index;
        func_094418(moby->descriptor, &matrix, joint);
        func_1AEE38(&data->joints[1].rotation, &matrix, &direction, joint);
    }

    if (moby->state == 9 && data->mode == 4) {
        const float speed = 0.20000001788139343f;
        const float damping = 0.8187307715415955f;
        Vec3 position;
        Vec3 direction;
        float target[2];
        Quat rotation;
        Quat inverse;
        Matrix4 local;
        Matrix4 world;
        float angle;

        if (data->tracking) {
            float dx, dz, length, velocity, distance;

            func_1B3F30(target);
            dx = data->target[0] - target[0];
            dz = data->target[1] - target[1];
            length = __builtin_sqrtf(dx * dx + dz * dz);
            velocity = (data->velocity + length * speed) * damping;
            distance = velocity + length * damping;
            data->velocity = velocity - distance * speed;
            if (distance <= 0.0f) {
                data->velocity = 0.0f;
                data->target[0] = target[0];
                data->target[1] = target[1];
            } else {
                float factor = distance / length;
                data->target[0] = target[0] + dx * factor;
                data->target[1] = target[1] + dz * factor;
            }
        } else {
            func_1B3F30(data->target);
            data->velocity = 0.0f;
            data->tracking = 1;
        }

        position.x = data->target[0];
        position.y = D_0026F55C;
        position.z = data->target[1];
        func_1B4C48(&direction, &data->anchor, &position);
        i = data->aim.index;
        func_094418(moby->descriptor, &local, i);
        func_1363B8(&world, &local, &moby->transform);
        func_1AEE38(&rotation, &world, &direction, i);
        func_1343C8(&inverse, &data->aim.rotation);
        func_133FA0(&rotation, &rotation, &inverse);

        if (rotation.w < 0.9990000128746033f) {
            float sine;
            float norm;
            angle = acosf(clamp(rotation.w, -1.0f, 1.0f));
            angle = clamp(angle, -maxTurn, maxTurn);
            sine = sinf(angle);
            norm = rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z;
            if (!(norm < smallLength)) {
                float factor = sine / __builtin_sqrtf(norm);
                rotation.x *= factor;
                rotation.z *= factor;
                rotation.y *= factor;
            }
            rotation.w = cosf(angle);
            func_133FA0(&data->aim.rotation, &rotation, &data->aim.rotation);
        }
    } else if (data->mode == 2) {
        data->aim.rotation.w = 1.0f;
        data->aim.rotation.x = 0.0f;
        data->aim.rotation.z = 0.0f;
        data->aim.rotation.y = 0.0f;
    }
}
