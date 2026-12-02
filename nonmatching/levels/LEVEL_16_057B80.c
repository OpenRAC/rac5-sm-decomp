typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Transform;

typedef struct {
    unsigned char pad_00[0x24];
    unsigned int key;
} ContactType;

typedef struct {
    unsigned char pad_00[0x40];
    const ContactType *type;
} Contact;

typedef struct {
    Transform transform;
    unsigned char pad_40[0xC2];
    unsigned short animation_mode;
    unsigned char pad_104[4];
    unsigned short phase;
    unsigned char pad_10A[0x1D2];
    float lower_height, upper_height;
    unsigned char pad_2E4[0x50];
    Contact *contact;
    unsigned char pad_338[0x34];
    float transition_time;
    unsigned char pad_370[0x22C];
    Transform *visible;
} Actor;

typedef struct {
    Vec4 orientation[2];
    unsigned char pad_20[0xC];
    Vec3 step;
    float spring_velocity;
    unsigned char pad_3C[8];
    int next_phase;
    unsigned int frames;
    Transform *target;
    unsigned char skip_ground;
} Motion;

typedef struct {
    float stiffness, damping, limit;
} Spring;

typedef struct {
    Vec3 normal;
    unsigned short flags, material;
    void *object;
    int kind;
    unsigned char pad_18[8];
} CollisionHit;

extern Motion D_001EB880;
extern const Vec3 D_001C3A80;
extern const Spring D_001C3A90;
extern float D_0019AD24;
extern float D_001C2E24, D_001C2E28, D_001C2E2C;

extern void func_1044F0(Vec3 *out, Transform *transform, const Vec3 *local);
extern void func_102AE8(Vec4 *out, const Transform *transform);
extern void *func_102958(void *out, const Vec4 *a, const Vec4 *b, float blend);
extern Transform *func_102AC0(Transform *out, Vec4 *orientation);
extern int func_045A38(float bias, float distance, Actor *actor, float *height,
                        const void *filter, int *kind, Vec3 *normal);
extern int func_06FB50(Transform *part, int mode);
extern void func_06FCA8(Transform *part, unsigned int animation, float blend,
                            int offset, int active, float time);
extern int func_01DC98(Vec4 *position, Vec3 *point, Vec3 *correction,
                           Vec3 *offset, float *distance, CollisionHit *hit,
                           const Vec4 *center, int flags, int filter, float radius);
extern float sqrtf(float value);

static inline void move(Actor *actor)
{
    actor->transform.row[3].x += D_001EB880.step.x;
    actor->transform.row[3].y += D_001EB880.step.y;
    actor->transform.row[3].z += D_001EB880.step.z;
}

static inline void set_height(Actor *actor, float height)
{
    actor->upper_height = height;
    actor->transform.row[3].y = height;
    actor->lower_height = height;
}

void func_057B80(Actor *actor)
{
    Transform *transform = &actor->transform;

    switch (actor->phase) {
    case 1:
        if (++D_001EB880.frames < 20)
            break;
        if (D_001EB880.frames == 20) {
            Vec3 target;

            func_1044F0(&target, D_001EB880.target, &D_001C3A80);
            D_001EB880.step.x = (target.x - transform->row[3].x) * 0.2f;
            D_001EB880.step.y = (target.y - transform->row[3].y) * 0.2f;
            D_001EB880.step.z = (target.z - transform->row[3].z) * 0.2f;
            func_102AE8(&D_001EB880.orientation[0], transform);
            func_102AE8(&D_001EB880.orientation[1], D_001EB880.target);
        }
        if (D_001EB880.frames < 25) {
            move(actor);
            if (D_001EB880.frames < 25) {
                Vec4 orientation;
                float blend = (((float)D_001EB880.frames + 1.0f) - 20.0f) / 5.0f;

                func_102958(&orientation, &D_001EB880.orientation[0], &D_001EB880.orientation[1], blend);
                func_102AC0(transform, &orientation);
            }
        }
        break;
    case 2:
        move(actor);
        break;
    case 3: {
        float height = 0.0f;
        int clear;

        D_001EB880.step.y -= 0.02777778f;
        move(actor);
        if (D_001EB880.skip_ground)
            break;
        clear = func_045A38(0.0f, D_001C2E24, actor, &height, 0, 0, 0);
        if (actor->contact != 0 && actor->contact->type->key == 0xB90E7A60u) {
            actor->animation_mode = 0x46;
            set_height(actor, height);
        } else if (clear == 0) {
            set_height(actor, height);
            D_001EB880.next_phase = 4;
        }
        break;
    }
    case 4:
    case 7:
        if (func_06FB50(actor->visible, 0) != 0) {
            actor->animation_mode = 0;
            actor->transition_time = 0.0f;
            func_06FCA8(actor->visible, 0, 0.1f, 0, 1, 0.0f);
        }
        break;
    case 5:
        if (func_06FB50(actor->visible, 0) != 0)
            D_001EB880.next_phase = 6;
        break;
    case 6: {
        float height = 0.0f;
        int steps = (int)(D_0019AD24 * 59.998802f);
        int i;

        if (steps > 1)
            steps = 2;
        for (i = 0; i < steps; ++i) {
            float velocity = (0.083333336f - D_001EB880.step.y) * D_001C3A90.stiffness -
                             D_001EB880.spring_velocity * D_001C3A90.damping;

            if (D_001C3A90.limit < velocity)
                velocity = D_001C3A90.limit;
            else if (velocity < -D_001C3A90.limit)
                velocity = -D_001C3A90.limit;
            D_001EB880.spring_velocity = velocity;
            D_001EB880.step.y += velocity;
        }
        transform->row[3].y -= D_001EB880.step.y;
        if (func_045A38(0.0f, D_001C2E24, actor, &height, 0, 0, 0) == 0) {
            set_height(actor, height);
            D_001EB880.next_phase = 7;
        }
        break;
    }
    }

    if (actor->phase != 1) {
        Vec4 position;
        Vec3 point, correction, offset;
        float distance;
        CollisionHit hit;
        Vec4 *right = &transform->row[0];
        Vec4 *up = &transform->row[1];
        Vec4 *forward = &transform->row[2];

        position.x = transform->row[3].x;
        position.y = transform->row[3].y + D_001C2E2C;
        position.z = transform->row[3].z;
        position.w = D_001C2E28;
        if (func_01DC98(&position, &point, &correction, &offset, &distance,
                            &hit, &position, 0x68, 0, position.w) != 0 &&
            actor->phase == 3 &&
            hit.normal.x * forward->x + hit.normal.y * forward->y +
            hit.normal.z * forward->z <= -0.866f) {
            float magnitude;

            D_001EB880.next_phase = 5;
            forward->x = -hit.normal.x;
            forward->z = -hit.normal.z;
            forward->y = -hit.normal.y;
            right->x = up->y * forward->z - up->z * forward->y;
            right->y = up->z * forward->x - up->x * forward->z;
            right->w = 0.0f;
            right->z = up->x * forward->y - up->y * forward->x;
            magnitude = right->x * right->x + right->y * right->y + right->z * right->z;
            if (!(magnitude < 2.384185791015625e-7f)) {
                float scale = 1.0f / sqrtf(magnitude);

                right->x *= scale;
                right->z *= scale;
                right->y *= scale;
            }
            up->x = forward->y * right->z - forward->z * right->y;
            up->y = forward->z * right->x - forward->x * right->z;
            up->z = forward->x * right->y - forward->y * right->x;
            up->w = 0.0f;
        }
        position.y -= D_001C2E2C;
        transform->row[3].x = position.x;
        if (transform->row[3].y < position.y)
            transform->row[3].y = position.y;
        transform->row[3].z = position.z;
    }

    actor->visible->row[2] = transform->row[2];
    actor->visible->row[0] = transform->row[0];
    actor->visible->row[1] = transform->row[1];
    actor->visible->row[3] = transform->row[3];
}

/*
 * USA LEVEL_16.REL 0x057B80 to 0x058330 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1888 of 1968 code bytes, 465 differing words, first at +0x0.
 * Packed switch table has 6 differing words, first at +0x4.
 * Review the quaternion wrapper contract and the unused second stack word in the collision call, then compare division and square-root scheduling.
 */
