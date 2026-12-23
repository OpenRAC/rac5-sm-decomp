/* RAC5 role
 * Symbol: func_19D660
 * Name: UpdateFallingStatue
 * Kind: descriptive
 * Subsystem: Moby / Statue
 * Confidence: high
 * Behavior: Updates a statue that is pushed over. While it is idle, the
 *   function projects its position on each active edge object of the found
 *   class; when the statue is within a short distance in front of an edge, it
 *   starts the linked camera and enters the tipping phase. If no trigger flag
 *   arrives within 2.5 seconds, the camera is given back. After the trigger it
 *   plays a sound, shakes the ground and emits particles, then follows three
 *   curves over three seconds that tilt the up axis, and a fourth second that
 *   blends the axis and the position to the linked target object. After that
 *   it rotates about its side axis until its up axis matches the target, plays
 *   the landing sound with a second shake, and keeps its bounds in the
 *   collision grid. At 13 seconds it sets progress bit 2 of entry 50 and
 *   raises flag 0x10.
 * Evidence: The function is the update slot of the class Lvl07Statue. The
 *   activate function LEVEL_07:0x19D280 fills the same state: saved matrix, up
 *   vector, time, sound, target object and the class record searched in
 *   D_0021D094. D_00239B80 holds three rows of four curve points and
 *   D_00239B70 the matching tilt amounts. func_082B38 plays sounds,
 *   func_0127B0 receives the position, two radii and strengths, and
 *   func_19EB08 emits particles on the statue.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19D660; one complete USA placement
 */

/* LEVEL_07.REL:0x19D660 */
typedef struct Object Object;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x34 - 0x18];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Link {
    Object *camera_00;
    Object *source_04;
} Link;

typedef struct State {
    unsigned short index_00;
    unsigned char kind_02;
    unsigned char region_03;
    Object *owner_04;
    Matrix matrix_08;
    Vec3 up_48;
    float time_54;
    void *sound_58;
} State;

struct Object {
    Matrix matrix_00;
    Class *class_40;
    unsigned char variant_44;
    unsigned char phase_45;
    unsigned char step_46;
    char pad_47[0x54 - 0x47];
    Link *link_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x70 - 0x68];
    float timer_70;
};

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Area {
    char pad_00[0x30];
    Vec3 position_30;
    char pad_3C[0x54 - 0x3C];
    Vec3 *direction_54;
    char pad_58[0x64 - 0x58];
    unsigned int flags_64;
    char pad_68[0x80 - 0x68];
} Area;

typedef struct ObjectClass {
    char pad_00[0xC];
    Area *areas_0C;
    char pad_10[0x20];
    unsigned int count_30;
} ObjectClass;

typedef struct Sound {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float near_1C;
    float far_20;
} Sound;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern "C" {
extern int D_002082B8;
extern struct {
    ObjectClass *found;
} D_0021D094;
extern Sound *D_0021D098;
extern Sound *D_0021D09C;
extern const float D_00239B70[4];
extern const float D_00239B80[3][4];
extern Grid D_00244FF8[];

extern float sqrtf(float value);
extern void func_001088(int slot, void *update, Object *camera);
extern void *func_001370(float *horizontal, float *vertical, int slot, Object *camera);
extern void *func_003008(float *horizontal, float *vertical, int slot, int player);
extern void func_0127B0(Vec3 *position, float a, float b, float c, float d, float e, float f);
extern void func_027830(int index, unsigned char value, unsigned char bit);
extern void func_082B38(Object *object, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c,
                        float volume, float pitch, float near_distance, float far_distance);
extern void func_082CA0(void *sound);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_089EB8(unsigned int value);
extern void func_0970F8(Grid *grid, State *state, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_0976E0(Grid *grid, unsigned int index);
extern void func_0A2190(float value, int index);
extern void func_127588(Vec3 *out, const Vec3 *vector, const Vec3 *axis, float angle);
extern void func_19EB08(Object *object);
}

static inline void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Lerp3(Vec3 *d, const Vec3 *a, const Vec3 *b, float t)
{
    d->x = a->x + (b->x - a->x) * t;
    d->y = a->y + (b->y - a->y) * t;
    d->z = a->z + (b->z - a->z) * t;
}

static inline void Flatten(Vec2 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->z;
}

static inline void AddFlat(Vec2 *d, const Vec3 *a, const Vec2 *b)
{
    d->x = a->x + b->x;
    d->y = a->z + b->y;
}

static inline void SubFlat(Vec2 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->z - b->z;
}

static inline float Dot2(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static inline float DistanceSquaredFlat(const Vec3 *a, const Vec2 *b)
{
    float dx = a->x - b->x;
    float dy = a->z - b->y;

    return dx * dx + dy * dy;
}

static inline int IsActive(const Area *area)
{
    return area->flags_64 & 1;
}

static inline void Advance(Area **area)
{
    *area += 1;
}

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline void Normalize3(Vec3 *v)
{
    float square = Dot3(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float SmoothStep(const float *start, const float *end, float t)
{
    float square;

    if (t <= 0.0001f)
        return *start;
    if (t >= 0.999f)
        return *end;
    square = t * t;
    return (*end - *start) * (square * -2.0f * t + square * 3.0f) + *start;
}

static inline void SmoothStep3(Vec3 *d, const Vec3 *start, const Vec3 *end, float t)
{
    d->x = SmoothStep(&start->x, &end->x, t);
    d->y = SmoothStep(&start->y, &end->y, t);
    d->z = SmoothStep(&start->z, &end->z, t);
}

static inline float Curve(const float (*curves)[4], int index, float t)
{
    float square = t * t;
    float y0 = curves[index][0];
    float y1 = curves[index][1];
    float y2 = curves[index][2];
    float y3 = curves[index][3];
    float a = y3 - y2 - y0 + y1;
    float b = y0 - y1 - a;
    float c = y2 - y0;

    return a * square * t + b * square + c * t + y1;
}

static inline void Play(Object *object, Sound *sound, void **handle)
{
    if (sound)
        func_082B38(object, sound, handle, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->near_1C, sound->far_20);
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Release(Grid *grid, State *state)
{
    if (state->index_00 != 0xFFFF) {
        func_0976E0(grid, state->index_00);
        state->index_00 = 0xFFFF;
    }
}

static inline void Relink(State *state, int region, Vec4 *low, Vec4 *high, unsigned int flags)
{
    Release(&D_00244FF8[state->region_03], state);
    state->region_03 = region;
    func_0970F8(&D_00244FF8[region], state, low, high, flags);
}

static inline void MoveLink(State *state, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, state->owner_04)) {
        int region = SelectGrid(high.x - low.x, high.z - low.z);

        Relink(state, region, &low, &high, flags);
    } else {
        Release(&D_00244FF8[state->region_03], state);
    }
}

extern "C" void func_19D660(Object *object)
{
    Link *link = object->link_54;
    State *state = object->state_58;

    if (object->phase_45 == 0) {
        Area *it = D_0021D094.found->areas_0C;
        Area *end = it + D_0021D094.found->count_30;

        for (; it != end; Advance(&it)) {
            Area *area = it;
            float edge = 0.0f;
            float reach = 2.5f;
            const Vec3 *axis = area->direction_54;

            if (IsActive(area)) {
                Vec2 point;
                Vec2 offset;
                Vec2 direction;
                float distance;

                SubFlat(&offset, (Vec3 *)&object->matrix_00.position, &area->position_30);
                Flatten(&direction, axis);
                distance = Dot2(&direction, &offset);
                if (!(distance < edge)) {
                    float scale = distance / Dot2(&direction, &direction);

                    direction.x *= scale;
                    direction.y *= scale;
                    AddFlat(&point, &area->position_30, &direction);
                    if (DistanceSquaredFlat((Vec3 *)&object->matrix_00.position, &point) < reach) {
                        object->timer_70 = 0.0f;
                        func_001088(0, (void *)func_001370, link->camera_00);
                        object->phase_45 = 1;
                        func_089EB8(0);
                    }
                }
            } else {
                return;
            }
        }
    } else if (object->phase_45 == 1) {
        object->timer_70 += 0.033333335f;
        if (object->step_46 == 0) {
            if (!(object->flags_64 & 0x200000)) {
                if (object->timer_70 > 2.5f) {
                    func_089EB8(2);
                    func_001088(0, (void *)func_003008, 0);
                    object->phase_45 = 0;
                }
            } else {
                Play(object, D_0021D098, &state->sound_58);
                func_0127B0((Vec3 *)&object->matrix_00.position, 2500.0f, 2500.0f, 0.0f, 30.0f, 30.0f, 0.2f);
                func_19EB08(object);
                object->step_46 = 1;
            }
        } else if (object->step_46 == 1) {
            float time = state->time_54 + 0.016666668f;

            state->time_54 = time;
            if (time > 4.0f) {
                state->time_54 = 0.0f;
                object->step_46 = 2;
            } else if (time > 3.0f) {
                float t = time - 3.0f;

                SmoothStep3((Vec3 *)&object->matrix_00.up, &state->up_48, (Vec3 *)&state->matrix_08.up, t);
                Normalize3((Vec3 *)&object->matrix_00.up);
                Cross3((Vec3 *)&object->matrix_00.forward, (Vec3 *)&state->matrix_08.side, (Vec3 *)&object->matrix_00.up);
                Normalize3((Vec3 *)&object->matrix_00.forward);
                Cross3((Vec3 *)&object->matrix_00.side, (Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward);
                SmoothStep3((Vec3 *)&object->matrix_00.position, (Vec3 *)&state->matrix_08.position, (Vec3 *)&link->source_04->matrix_00.position, t);
            } else if (time > 2.0f) {
                float t = time - 2.0f;
                float weight = Curve(D_00239B80, 2, t);
                Vec3 target;
                Vec3 blend;

                AddScaled(&target, (Vec3 *)&state->matrix_08.up, (Vec3 *)&state->matrix_08.forward, D_00239B70[2]);
                blend.x = (target.x - state->matrix_08.up.x) * t + state->matrix_08.up.x;
                blend.y = (target.y - state->matrix_08.up.y) * t + state->matrix_08.up.y;
                blend.z = (target.z - state->matrix_08.up.z) * t + state->matrix_08.up.z;
                Lerp3((Vec3 *)&object->matrix_00.up, &state->up_48, &blend, weight);
                Normalize3((Vec3 *)&object->matrix_00.up);
                Cross3((Vec3 *)&object->matrix_00.forward, (Vec3 *)&state->matrix_08.side, (Vec3 *)&object->matrix_00.up);
                Normalize3((Vec3 *)&object->matrix_00.forward);
                Cross3((Vec3 *)&object->matrix_00.side, (Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward);
                if (t + 0.016666668f > 1.0f)
                    Copy3(&state->up_48, (Vec3 *)&object->matrix_00.up);
            } else if (time > 1.0f) {
                float t = time - 1.0f;
                float weight = Curve(D_00239B80, 1, t);
                Vec3 blend;
                Vec3 target;

                AddScaled(&target, (Vec3 *)&state->matrix_08.up, (Vec3 *)&state->matrix_08.forward, D_00239B70[1]);
                blend.x = (target.x - state->matrix_08.up.x) * t + state->matrix_08.up.x;
                blend.y = (target.y - state->matrix_08.up.y) * t + state->matrix_08.up.y;
                blend.z = (target.z - state->matrix_08.up.z) * t + state->matrix_08.up.z;
                Lerp3((Vec3 *)&object->matrix_00.up, &state->up_48, &blend, weight);
                Normalize3((Vec3 *)&object->matrix_00.up);
                Cross3((Vec3 *)&object->matrix_00.forward, (Vec3 *)&state->matrix_08.side, (Vec3 *)&object->matrix_00.up);
                Normalize3((Vec3 *)&object->matrix_00.forward);
                Cross3((Vec3 *)&object->matrix_00.side, (Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward);
                if (t + 0.016666668f > 1.0f)
                    Copy3(&state->up_48, (Vec3 *)&object->matrix_00.up);
            } else {
                float weight;
                Vec3 target;

                AddScaled(&target, (Vec3 *)&state->matrix_08.up, (Vec3 *)&state->matrix_08.side, D_00239B70[0]);
                weight = Curve(D_00239B80, 0, state->time_54);
                Lerp3((Vec3 *)&object->matrix_00.up, (Vec3 *)&state->matrix_08.up, &target, weight);
                Normalize3((Vec3 *)&object->matrix_00.up);
                Cross3((Vec3 *)&object->matrix_00.forward, (Vec3 *)&state->matrix_08.side, (Vec3 *)&object->matrix_00.up);
                Normalize3((Vec3 *)&object->matrix_00.forward);
                Cross3((Vec3 *)&object->matrix_00.side, (Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward);
                Copy3(&state->up_48, (Vec3 *)&object->matrix_00.up);
            }
        } else if (object->step_46 == 2) {
            if (!(D_002082B8 & 3))
                func_19EB08(object);
            func_0A2190(3.7f, 0);
            if (Dot3((Vec3 *)&object->matrix_00.up, (Vec3 *)&link->source_04->matrix_00.up) > 0.99f) {
                Play(object, D_0021D09C, 0);
                func_082CA0(state->sound_58);
                func_0127B0((Vec3 *)&object->matrix_00.position, 2500.0f, 2500.0f, 0.0f, 40.0f, 40.0f, 0.5f);
                Copy3((Vec3 *)&object->matrix_00.up, (Vec3 *)&link->source_04->matrix_00.up);
                object->step_46 = 3;
            } else {
                state->time_54 += 0.0005f;
                func_127588((Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.side, state->time_54);
            }
            Cross3((Vec3 *)&object->matrix_00.forward, (Vec3 *)&state->matrix_08.side, (Vec3 *)&object->matrix_00.up);
            Cross3((Vec3 *)&object->matrix_00.side, (Vec3 *)&object->matrix_00.up, (Vec3 *)&object->matrix_00.forward);
            MoveLink(state, GetRegionFlags(object));
        } else if (object->step_46 == 3) {
            if (object->timer_70 >= 13.0f) {
                func_027830(0x32, 1, 2);
                func_089EB8(2);
                func_001088(0, (void *)func_003008, 0);
                object->flags_64 |= 0x10;
            }
        }
    }
}
