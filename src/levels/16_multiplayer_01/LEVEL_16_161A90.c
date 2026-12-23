/* RAC5 role
 * Symbol: func_161A90
 * Name: UpdateMutantChase
 * Kind: inferred
 * Subsystem: Moby / Mutant
 * Confidence: medium
 * Behavior: Runs one frame of the state in which a creature runs at its
 *   target. Within 2.25 units it hits the target once through the damage
 *   method of the target and, when the animation is over, stores the next
 *   phase given by func_160C70. Farther away it keeps the present matrix,
 *   starts the running animation when the start animation is over, and moves
 *   toward the target with an animation speed that follows the movement speed.
 *   When the mover then reports state 1, it puts the old matrix back and
 *   returns to phase 0.
 * Evidence: func_160758 changes the phase of the same object and func_186CE8
 *   runs the surface movement. The caller LEVEL_16:0x160590 reaches this
 *   function from one case of its state table. The once-only flag at +0xCC of
 *   the state guards the damage call. That the target is a player is inferred
 *   from the body pointer at +0x59C.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x161A90; one complete USA placement
 */

/* LEVEL_16.REL:0x161A90 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*damage_20)(float amount, void *target, int event, int kind, Vec4 *position, Vec4 *direction, Object *source);
} Class;

typedef struct {
    char pad_00[0x40];
    Class *class_40;
} Body;

typedef struct {
    char pad_00[0x30];
    Vec4 position_30;
    char pad_40[0x55C];
    Body *body_59C;
} Player;

typedef struct {
    char pad_00[0xC];
    unsigned short flags_0C;
} Probe;

typedef struct {
    char pad_00[0x34];
    float speed_34;
    char pad_38[8];
    int state_40;
    Probe probe_44;
} Mover;

typedef struct {
    Matrix matrix_00;
    Mover mover_40;
    char pad_94[0x10];
    Player *target_A4;
    char pad_A8[0x24];
    unsigned char hit_CC;
    unsigned char active_CD;
} State;

typedef struct {
    char pad_00[8];
    float speed_08;
} Animation;

struct Object {
    char pad_00[0x30];
    Vec4 position_30;
    char pad_40[5];
    unsigned char mode_45;
    char pad_46[2];
    Animation *animation_48;
    char pad_4C[0xC];
    State *state_58;
    char pad_5C[0x14];
    int timer_70;
};

extern char D_001D5A80[];
extern struct {
    float value;
} D_002E5360;

extern int func_06FDC0(Object *object);
extern int func_06FB50(void *object, int wait);
extern int func_160C70(Object *object);
extern void func_160758(Object *object, unsigned char from, unsigned char to);
extern void func_06FCA8(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern int func_186CE8(Mover *mover, void *matrix, void *goal, void *config, int flag);
extern int func_163950(void *position);

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = 0.0f;
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->m[8] = in->m[8];
    out->m[9] = in->m[9];
    out->m[10] = in->m[10];
    out->m[11] = in->m[11];
    out->m[0] = in->m[0];
    out->m[1] = in->m[1];
    out->m[2] = in->m[2];
    out->m[3] = in->m[3];
    out->m[4] = in->m[4];
    out->m[5] = in->m[5];
    out->m[6] = in->m[6];
    out->m[7] = in->m[7];
    out->m[12] = in->m[12];
    out->m[13] = in->m[13];
    out->m[14] = in->m[14];
    out->m[15] = in->m[15];
}

static inline void SetProbeFlag(Probe *probe, unsigned int flag)
{
    probe->flags_0C |= flag;
}

static inline int IsMoving(const Mover *mover)
{
    return mover->state_40 == 3 || mover->state_40 == 4;
}

static inline void SetMode(Object *object, unsigned char mode)
{
    func_160758(object, object->mode_45, mode);
}

void func_161A90(void *param)
{
    State *state;
    Player *target;
    Vec4 *goal;
    Vec4 delta;
    Matrix previous;
    int animation;
    Object *object = param;

    state = object->state_58;
    target = state->target_A4;
    goal = &target->position_30;
    Subtract(&delta, goal, (Vec4 *)&state->matrix_00.m[12]);
    animation = func_06FDC0(object);
    if (LengthSquared(&delta) <= 5.0625f) {
        if (!state->hit_CC) {
            target->body_59C->class_40->damage_20(0.0f, target->body_59C, 9, 1, &object->position_30, &delta, object);
            state->hit_CC = 1;
        }
        if (func_06FB50(object, animation != 4)) {
            state->active_CD = 0;
            SetMode(object, func_160C70(object));
        }
        return;
    }
    CopyMatrix(&previous, &state->matrix_00);
    if (animation == 4 && func_06FB50(object, 0))
        func_06FCA8(object, 3, 0.15f, 0, 1, 0.0f);
    SetProbeFlag(&state->mover_40.probe_44, 8);
    if (animation == 3 || IsMoving(&state->mover_40)) {
        func_186CE8(&state->mover_40, state, goal, D_001D5A80, 0);
        object->animation_48->speed_08 = state->mover_40.speed_34 * D_002E5360.value;
    }
    func_163950(&state->matrix_00.m[12]);
    if (state->mover_40.state_40 == 1) {
        CopyMatrix(&state->matrix_00, &previous);
        SetMode(object, 0);
        object->timer_70 = 0;
    }
}
