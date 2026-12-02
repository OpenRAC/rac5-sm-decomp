/* Complete the pending actor event using the projected displacement. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 rows[4];
} Matrix;

typedef struct Subject Subject;

struct Subject {
    unsigned char pad00[0x100];
    short event_mode;
    unsigned char pad102[0x49A];
    Matrix *orientation;
    unsigned char pad5A0[0x448];
    unsigned char use_origin;
    unsigned char pad9E9[3];
    Vec3 origin;
    Vec3 velocity;
};

typedef struct {
    Subject *subject;
    Vec3 position;
} EventState;

typedef struct {
    unsigned char pad00[0x46];
    unsigned char event;
    unsigned char pad47[0x11];
    EventState *state;
} Actor;

extern float D_00391A40;
extern float D_00391A44;
extern float sqrtf(float value);
extern float func_07CFB8(Subject *subject, Matrix *out, int joint);
extern void func_143990(Subject *subject, Matrix *orientation, Vec4 *origin,
                        Vec3 *direction, float strength);

void func_1464D8(Actor *actor)
{
    if (actor->event == 1) {
        EventState *state = actor->state;
        Subject *subject = state->subject;
        Matrix *orientation = subject->orientation;
        Matrix joint;
        Vec4 origin;
        Vec3 direction;
        const Vec3 *axis = &orientation->rows[1].xyz;
        float projection;
        float distance;
        float length_squared;

        func_07CFB8(subject, &joint, 4);
        if (subject->use_origin) {
            origin.xyz.x = subject->origin.x + subject->velocity.x * 0.02f;
            origin.xyz.y = subject->origin.y + subject->velocity.y * 0.02f;
            origin.xyz.z = subject->origin.z + subject->velocity.z * 0.02f;
        } else {
            origin.xyz.x = (joint.rows[3].xyz.x + joint.rows[2].xyz.x * -0.1f)
                         + joint.rows[0].xyz.x * 0.4f;
            origin.xyz.y = (joint.rows[3].xyz.y + joint.rows[2].xyz.y * -0.1f)
                         + joint.rows[0].xyz.y * 0.4f;
            origin.xyz.z = (joint.rows[3].xyz.z + joint.rows[2].xyz.z * -0.1f)
                         + joint.rows[0].xyz.z * 0.4f;
            origin.w = joint.rows[3].w;
        }
        if (subject->event_mode == 1)
            origin.xyz.y += 0.1f;

        direction.x = state->position.x - origin.xyz.x;
        direction.y = state->position.y - origin.xyz.y;
        direction.z = state->position.z - origin.xyz.z;
        projection = (direction.x * axis->x + direction.y * axis->y)
                   + direction.z * axis->z;
        direction.x += axis->x * -projection;
        direction.y += axis->y * -projection;
        direction.z += axis->z * -projection;
        length_squared = (direction.x * direction.x + direction.y * direction.y)
                       + direction.z * direction.z;

        if (length_squared < 0.0000002384185791015625f) {
            distance = 0.0f;
        } else {
            float inverse_distance;

            distance = sqrtf(length_squared);
            inverse_distance = 1.0f / distance;
            direction.x *= inverse_distance;
            direction.y *= inverse_distance;
            direction.z *= inverse_distance;
        }

        if (0.0f <= projection) {
            func_143990(subject, orientation, &origin, &direction, D_00391A44);
        } else {
            float strength = distance / sqrtf((projection * -4.0f) / D_00391A40);

            func_143990(subject, orientation, &origin, &direction, strength);
        }
        actor->event = 0;
    }
}
