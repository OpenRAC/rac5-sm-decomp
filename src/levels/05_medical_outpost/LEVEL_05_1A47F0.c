/* RAC5 role
 * Symbol: func_1A47F0
 * Name: UpdateChargeTrails
 * Kind: descriptive
 * Subsystem: Weapons / Shock rocket
 * Confidence: medium
 * Behavior: Updates four light trails around an object. It sets the start
 *   and end colors of the trail style, the end color blended by the charge of
 *   the state against the limit of its level. For each trail it advances four
 *   phase angles, adds their sines and cosines to a yaw and a pitch angle,
 *   turns these into a unit direction with another axis order for each trail,
 *   adds a point 1.15 units long to the trail through func_0E9958, and draws a
 *   small sprite at that point.
 * Evidence: func_11CC58 blends two packed colors, func_0E9958 appends a
 *   point to a linked trail, func_0989B0 draws a sprite at a position; the
 *   neighbouring functions belong to the ShockRocket object. The use of the
 *   other fields of the trail record is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1A47F0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1A47F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    void *next;
    void *previous;
    char pad08[0x14];
    Vec3 origin;
} Trail;

typedef struct {
    Vec3 position;
    Vec3 side;
    float width;
    int flags;
} TrailPoint;

typedef struct {
    void *owner;
    Trail trails[4];
    float yaw[4];
    float pitch[4];
    float phase_a[4];
    float phase_b[4];
    float phase_c[4];
    float phase_d[4];
    char pad104[0x1070 - 0x104];
    float charge;
    int field_1074;
    int level;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    float pad2C;
    Vec3 position;
    char pad3C[0x58 - 0x3C];
    State *state;
} Object;

typedef struct {
    char pad00[0xC];
    unsigned int start_color;
    unsigned int end_color;
} TrailStyle;

typedef struct {
    unsigned int value;
} Color;

extern TrailStyle D_001F7CE0;
extern Color D_001F7D10;
extern Color D_001F7D14;
extern Color D_001F7D1C;
extern Vec3 D_00206D78;
extern float D_00213D88[];

extern float sinf(float x);
extern float cosf(float x);
extern float fmodf(float x, float y);
extern unsigned int func_11CC58(unsigned int a, unsigned int b, float t);
extern void func_0E9958(Trail *trail, const TrailPoint *point, int restart, float spacing);
extern void func_0989B0(const Vec3 *position, unsigned int texture, float width, float height, unsigned int color, int b);

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831854820251465f);
    if (angle < 0.0f)
        angle += 6.2831854820251465f;
    return angle;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void ScaleBy(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void AddTo(Vec3 *v, const Vec3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

void func_1A47F0(Object *object)
{
    State *state = object->state;
    TrailPoint point;
    unsigned int i;
    float sin_yaw;
    float cos_yaw;
    float sin_pitch;
    float cos_pitch;

    D_001F7CE0.start_color = 0x99FFFFFF;
    D_001F7CE0.end_color = func_11CC58(D_001F7D14.value, D_001F7D10.value, state->charge / D_00213D88[state->level]);
    for (i = 0; i < 4; i++) {
        state->phase_a[i] = WrapAngle(state->phase_a[i] + 0.07999999821186066f);
        state->phase_b[i] = WrapAngle(state->phase_b[i] + 0.10000000149011612f);
        state->phase_c[i] = WrapAngle(state->phase_c[i] + 0.03999999910593033f);
        state->phase_d[i] = WrapAngle(state->phase_d[i] + 0.07000000029802322f);
        state->pitch[i] += sinf(state->phase_a[i]) * 0.05999999865889549f + cosf(state->phase_b[i]) * 0.07000000029802322f;
        state->yaw[i] += sinf(state->phase_c[i]) * 0.05000000074505806f + cosf(state->phase_d[i]) * 0.09000000357627869f;
        state->yaw[i] = WrapAngle(state->yaw[i] + 0.15000000596046448f);
        state->pitch[i] = WrapAngle(state->pitch[i]);
        sin_yaw = sinf(state->yaw[i]);
        cos_yaw = cosf(state->yaw[i]);
        sin_pitch = sinf(state->pitch[i]);
        cos_pitch = cosf(state->pitch[i]);
        Copy(&point.position, &D_00206D78);
        switch (i & 3) {
        case 0:
            point.position.z = cos_yaw;
            point.position.x = sin_yaw * cos_pitch;
            point.position.y = sin_yaw * sin_pitch;
            break;
        case 1:
            point.position.x = cos_yaw;
            point.position.z = sin_yaw * cos_pitch;
            point.position.y = sin_yaw * sin_pitch;
            break;
        case 2:
            point.position.y = cos_yaw;
            point.position.x = sin_yaw * cos_pitch;
            point.position.z = sin_yaw * sin_pitch;
            break;
        case 3:
            point.position.z = cos_yaw;
            point.position.y = sin_yaw * cos_pitch;
            point.position.x = sin_yaw * sin_pitch;
            break;
        }
        Cross(&point.side, &object->forward, &point.position);
        ScaleBy(&point.position, 1.149999976158142f);
        point.width = 2.0f;
        point.flags = 0;
        Copy(&state->trails[i].origin, &object->position);
        func_0E9958(&state->trails[i], &point, 0, 0.029999999329447746f);
        AddTo(&point.position, &object->position);
        func_0989B0(&point.position, D_001F7D1C.value, 0.10000000149011612f, 0.10000000149011612f, 0xFFFFCC33, 0);
    }
}
