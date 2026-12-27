/* RAC5 role
 * Symbol: func_167C70
 * Name: CaptureJointMotion
 * Kind: descriptive
 * Subsystem: Animation
 * Confidence: high
 * Behavior: Refreshes joint 40 when storage exists. In state four transforms a local
 *   point, takes velocity from the second axis times -0.48 and marks the sample ready.
 * Evidence: D_002293B0 supplies the point with homogeneous coordinate one. Only state
 *   four writes the ready flag.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x168FA8
 */
typedef float Vec3[3];
typedef struct {
    float f[4];
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float v[4];
} Vector;

typedef struct State {
    unsigned char pad_00[0x94];
    Vec3 point;
    Vec3 velocity;
    unsigned char pad_AC[0x54];
    Matrix *joint;
    unsigned char pad_104[0x12];
    unsigned char ready;
} State;

typedef struct Actor {
    unsigned char pad_00[0x45];
    unsigned char state;
    unsigned char pad_46[0x12];
    State *data;
} Actor;

extern const Vec3 D_002293B0;
extern float func_07D5E8(void *actor, void *matrix, int joint);
extern void func_123FF0(Vec4 *out, Matrix *matrix, Vector *point);

static __inline__ void copy_vec3(Vec3 *out, const float *in)
{
    (*out)[0] = in[0];
    (*out)[1] = in[1];
    (*out)[2] = in[2];
}

static __inline__ void scale_vec3(Vec3 *out, const float *in, float scale)
{
    (*out)[0] = in[0] * scale;
    (*out)[1] = in[1] * scale;
    (*out)[2] = in[2] * scale;
}

void func_167C70(void *argument)
{
    Actor *actor = argument;
    State *state = actor->data;

    if (state->joint != 0) {
        func_07D5E8(actor, state->joint, 0x28);
        if (actor->state == 4) {
            union {
                Vector input;
                Vec4 output;
            } point;

            point.input.v[0] = D_002293B0[0];
            point.input.v[1] = D_002293B0[1];
            point.input.v[2] = D_002293B0[2];
            point.input.v[3] = 1.0f;
            func_123FF0(&point.output, state->joint, &point.input);
            copy_vec3(&state->point, point.output.f);
            scale_vec3(&state->velocity, &state->joint->m[4], -0.48f);
            state->ready = 1;
        }
    }
}
