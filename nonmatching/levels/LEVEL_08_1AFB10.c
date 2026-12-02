/* USA LEVEL_08:0x1AFB10, 1480 bytes.
 * The +0xDC callback updates attached parts, the transform and the draw data.
 * Resolve the draw wrapper's return contract and measure the pinned link
 * when WSL transport is available.
 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char reserved_00[0x30];
    float active_position[3];
    float active_direction[3];
    float next_position[3];
    float next_direction[3];
    float random[2];
} DrawRecord;

typedef struct {
    char reserved_00[0x34];
    float height;
} HeightSource;

typedef struct {
    char reserved_00[0xe4];
    float joint_position[3];
    char reserved_f0[0xec];
    char *parts[7];
    DrawRecord draw[4];
    Matrix *transform;
    char reserved_39c[0x2e];
    unsigned char place_parts;
    unsigned char reset_draw;
} State;

typedef struct {
    char reserved_00[0x30];
    float position[3];
    char reserved_3c[8];
    union {
        unsigned int word;
        unsigned char bytes[4];
    } state_id;
    char reserved_48[0xc];
    HeightSource **height_source;
    State *state;
} Actor;

extern unsigned int D_0023CB38;
extern int D_0026F760[4];
extern char D_00251BE0[];
extern int rand(void);
extern void func_085008(void *actor, float *position, int joint);
extern void func_1897B0(char *part, void *actor, float *position);
extern float func_084F28(int actor, int matrix, int joint);
extern void func_1AF750(Matrix *matrix);
extern void func_1B4058(float *origin, float *target);
extern int func_230578(int count);
extern void func_2300E8(DrawRecord *record, char *params, float *position,
                       float *direction);
extern void func_230270(DrawRecord *record, char *params, float phase);
extern int func_115CD8(int output, DrawRecord *record, char *params, int count,
                       float *first, float *second, float *direction,
                       float *position, float phase);
extern void func_230598(char *params, int count);

static inline void CopyVec3(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static inline void JointMatrix(Actor *actor, Matrix *matrix, int joint)
{
    func_084F28((int)actor, (int)matrix, joint);
}

void func_1AFB10(Actor *actor)
{
    State *state = actor->state;
    Matrix matrix;
    Matrix *transform;
    unsigned int i;

    if (state->place_parts) {
        float position[3];
        float step[3];

        func_085008(actor, position, 28);
        func_085008(actor, step, 29);
        step[0] = (step[0] - position[0]) * (1.0f / 6.0f);
        step[1] = (step[1] - position[1]) * (1.0f / 6.0f);
        step[2] = (step[2] - position[2]) * (1.0f / 6.0f);
        for (i = 0; i < 7; ++i) {
            func_1897B0(state->parts[i], actor, position);
            position[0] += step[0];
            position[1] += step[1];
            position[2] += step[2];
        }
    }

    if ((actor->state_id.word & 0x00ffff00u) == 0x200) {
        Matrix joint;
        HeightSource **height_source;
        float target[3];
        int side = 0;

        if (!(D_0023CB38 & 3))
            side = ((rand() >> 30) != 0) + 1;
        height_source = actor->height_source;
        JointMatrix(actor, &joint, 38);
        func_1AF750(&joint);
        if (side == 1) {
            target[0] = actor->position[0] + 0.75f;
            target[2] = actor->position[2] + 10.0f;
            target[1] = (*height_source)->height;
            func_1B4058(&joint.m[12], target);
        }
        JointMatrix(actor, &joint, 41);
        func_1AF750(&joint);
        if (side == 2) {
            target[0] = actor->position[0] - 0.75f;
            target[2] = actor->position[2] + 10.0f;
            target[1] = (*height_source)->height;
            func_1B4058(&joint.m[12], target);
        }
    } else if (actor->state_id.bytes[1] == 9) {
        func_085008(actor, state->joint_position, 35);
    }

    JointMatrix(actor, &matrix, 52);
    transform = state->transform;
    CopyVec3(&transform->m[8], &matrix.m[0]);
    CopyVec3(&transform->m[4], &matrix.m[8]);
    CopyVec3(&transform->m[0], &matrix.m[4]);
    CopyVec3(&transform->m[12], &matrix.m[12]);
    transform->m[15] = 1.0f;
    transform->m[3] = 0.0f;
    transform->m[7] = 0.0f;
    transform->m[11] = 0.0f;

    if (actor->state_id.bytes[1] != 4) {
        char *params = D_00251BE0;
        int output = func_230578(4);

        for (i = 0; i < 4; ++i) {
            DrawRecord *record = &state->draw[i];
            Matrix joint;
            float direction[3];
            float *primary = &joint.m[0];
            float *secondary = &joint.m[8];
            float *position = &joint.m[12];
            float inv_primary;
            float inv_secondary;

            JointMatrix(actor, &joint, D_0026F760[i]);
            inv_primary = 1.0f / __builtin_sqrtf(primary[0] * primary[0]
                                              + primary[1] * primary[1]
                                              + primary[2] * primary[2]);
            direction[0] = -(inv_primary * primary[0]);
            direction[1] = -(inv_primary * primary[1]);
            direction[2] = -(inv_primary * primary[2]);
            inv_secondary = 1.0f / __builtin_sqrtf(secondary[0] * secondary[0]
                                                + secondary[1] * secondary[1]
                                                + secondary[2] * secondary[2]);
            primary[0] = inv_secondary * secondary[0];
            primary[1] = inv_secondary * secondary[1];
            primary[2] = inv_secondary * secondary[2];
            position[0] += direction[0] * 0.4f;
            position[1] += direction[1] * 0.4f;
            position[2] += direction[2] * 0.4f;
            CopyVec3(secondary, direction);

            if (state->reset_draw)
                func_2300E8(record, params, position, secondary);
            CopyVec3(record->active_position, record->next_position);
            CopyVec3(record->active_direction, record->next_direction);
            CopyVec3(record->next_position, position);
            CopyVec3(record->next_direction, secondary);
            if (output) {
                func_230270(record, params, 0.0f);
                output = func_115CD8(output, record, params + 0x10, 2,
                                    primary, &joint.m[4], secondary,
                                    record->next_position,
                                    *(float *)(params + 8) + *(float *)(params + 0xc) * 0.0f);
            }
        }
        if (output)
            func_230598(params, 4);
        state->reset_draw = 0;
    }
}
