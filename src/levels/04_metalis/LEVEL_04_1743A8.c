/* RAC5 role
 * Symbol: func_1743A8
 * Name: ElectricXplo_Update
 * Kind: descriptive
 * Subsystem: Effects / Electric explosion
 * Confidence: high
 * Behavior: Per-frame update of an electric explosion. Selects the view
 *   stored in its state and, when the direction from the view to the object is
 *   within about 29 degrees of the view direction, updates the object, turns
 *   its angle by -150 and, while its emit time is positive, emits two
 *   particles 0.2 units in front of it toward the view. Then both times are
 *   lowered by one and the object is removed when its life is below 0.
 * Evidence: Installed as the electricXplo::update callback. func_000E08 is
 *   the accepted view selection, func_000FE0 the accepted accessor of the
 *   current view with D_00231740 as fallback, and func_07FAE8 the accepted
 *   removal call. When the angle gets negative it is set to 2048 minus the
 *   angle; the purpose of that sign is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1743A8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1743A8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
} View;

typedef struct {
    char pad_00[0x138];
    float life_138;
    int angle_13C;
    int view_140;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x1C];
    State *state_58;
    char pad_5C[0x14];
    float timer_70;
} Actor;

typedef struct {
    Vec3 position_00;
    float value_0C;
    float value_10;
    Vec3 direction_14;
    float value_20;
    const float *table_24;
} EffectInfo;

extern View D_00231740;
extern int D_00220E88;
extern const float D_00239E70[];

extern void func_000E08(int view);
extern View *func_000FE0(void);
extern void func_1736A8(Actor *o, float step);
extern void func_1046A0(int system, EffectInfo *info, int count, float a, float b);
extern void func_07FAE8(Actor *o, int mode);
extern float sqrtf(float x);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Neg(Vec3 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Mad(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (squared < 2.384185791015625e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(squared);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

void func_1743A8(Actor *o, float step)
{
    State *state = o->state_58;
    View *view;
    Vec3 delta;

    func_000E08(state->view_140);
    view = func_000FE0() ? func_000FE0() : &D_00231740;
    Sub(&delta, &o->pos_30, &view->pos_30);
    Normalize(&delta);
    if (Dot(&delta, &view->dir_20) > 0.875f) {
        func_1736A8(o, step);
        state->angle_13C -= 150;
        if (state->angle_13C < 0) {
            state->angle_13C = 0x800 - state->angle_13C;
        }
        if (D_00220E88 >= 0 && o->timer_70 > 0.0f) {
            Vec3 back;
            EffectInfo info;
            Vec3 position;

            Neg(&back, &delta);
            Mad(&position, &o->pos_30, &back, 0.2f);
            Copy(&info.position_00, &position);
            info.value_0C = 0.5f;
            info.value_10 = 0.55f;
            Copy(&info.direction_14, &back);
            info.value_20 = 0.1f;
            info.table_24 = D_00239E70;
            func_1046A0(D_00220E88, &info, 2, 0.0f, 0.0f);
        }
    }
    o->timer_70 -= 1.0f;
    state->life_138 -= 1.0f;
    if (state->life_138 < 0.0f) {
        func_07FAE8(o, 1);
    }
}
