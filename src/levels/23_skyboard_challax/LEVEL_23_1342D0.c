/* RAC5 role
 * Symbol: func_1342D0
 * Name: ActivateAirRaceBarrier
 * Kind: descriptive
 * Subsystem: Air race / Moving barrier
 * Confidence: high
 * Behavior: Activates a moving barrier of the air race. It returns -1 when
 *   the channel of the barrier is not used in this race. Otherwise it stores
 *   the start position, taken from a marker or from the object itself, and the
 *   unit direction to the end marker. With a start marker it finds the current
 *   part of the movement cycle from the phase and computes, for both strokes,
 *   the speed, the two accelerations and their distances. It then files the
 *   bounds of a solid barrier in the collision grid and flags a scaled matrix,
 *   and returns 1.
 * Evidence: The function is the activate slot of the class AirRaceBarrier.
 *   func_17DFA8 tests the channel bit, func_134E00 is the state change,
 *   func_078CC8 computes the bounds and func_08AF90 inserts the node in the
 *   grid. Flag 0x800000 is set when a matrix row is longer than about 1.005.
 *   The two model signatures that receive flag 0x1000 are not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1342D0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1342D0 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[8];
    unsigned int id_20;
    char pad_24[0x34 - 0x24];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Marker {
    char pad_00[0x34];
    Vec3 position_34;
} Marker;

typedef struct Config {
    unsigned int start_00;
    unsigned int end_04;
    float rise_08[2];
    float fall_10[2];
    float duration_18[2];
    float wait_20[2];
    float period_28[2];
    float phase_30;
    unsigned char channel_34;
} Config;

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Object *owner_10;
    struct Link *previous_14;
} Link;

typedef struct State {
    Vec3 origin_00;
    Vec3 start_0C;
    Vec3 direction_18;
    Link link_24;
    float speed_3C[2];
    float rise_rate_44[2];
    float fall_rate_4C[2];
    float rise_distance_54[2];
    float fall_distance_5C[2];
    float timer_64;
    unsigned char has_end_68;
    unsigned char has_start_69;
    char pad_6A;
    unsigned char phase_6B;
} State;

struct Object {
    Vec4 side_00;
    Vec4 up_10;
    Vec4 forward_20;
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    char pad_46[0x54 - 0x46];
    Config *config_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern unsigned int D_001DA194;
extern Grid D_001FCB78[];

extern float sqrtf(float x);
extern int func_17DFA8(unsigned int channel);
extern void func_134E00(Object *object, unsigned char previous, unsigned char next);
extern int func_078CC8(void *low, void *high, void *object);
extern void func_08AF90(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int ResolveMarker(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_001DA194 + *slot;
    return 1;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Subtract(Vec3 *d, const Vec3 *s)
{
    d->x -= s->x;
    d->y -= s->y;
    d->z -= s->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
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

static inline void InitLink(Link *link, Object *owner)
{
    link->owner_10 = owner;
    link->kind_0E = 2;
    link->previous_14 = 0;
    link->next_00 = 0;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void InsertLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;
    int wide;

    if (func_078CC8(&low, &high, link->owner_10)) {
        wide = SelectGrid(high.x - low.x, high.z - low.z);
        link->region_0F = wide;
        func_08AF90(&D_001FCB78[wide], link, &low, &high, flags);
    }
}

int func_1342D0(Object *object)
{
    Config *config = object->config_54;
    State *state = object->state_58;
    Variant *variant;
    unsigned int flags;
    int i;

    if (!func_17DFA8(config->channel_34)) {
        state->link_24.previous_14 = 0;
        return -1;
    }
    Copy(&state->origin_00, (Vec3 *)&object->position_30);
    state->has_start_69 = ResolveMarker(&config->start_00) != 0;
    if (state->has_start_69)
        Copy(&state->start_0C, &((Marker *)config->start_00)->position_34);
    else
        Copy(&state->start_0C, &state->origin_00);
    state->has_end_68 = ResolveMarker(&config->end_04) != 0;
    if (state->has_end_68) {
        Copy(&state->direction_18, &((Marker *)config->end_04)->position_34);
        Subtract(&state->direction_18, (Vec3 *)&object->position_30);
        Normalize(&state->direction_18);
    }
    if (state->has_start_69) {
        state->timer_64 = config->phase_30;
        if (state->timer_64 < config->wait_20[1]) {
            state->phase_6B = 1;
            state->timer_64 = config->wait_20[1] - state->timer_64;
            func_134E00(object, object->mode_45, 1);
        } else {
            state->timer_64 -= config->wait_20[1];
            if (state->timer_64 < config->duration_18[1]) {
                state->phase_6B = 1;
                state->timer_64 = config->duration_18[1] - state->timer_64;
                func_134E00(object, object->mode_45, 2);
            } else {
                state->timer_64 -= config->duration_18[1];
                if (state->timer_64 < config->wait_20[0]) {
                    state->phase_6B = 0;
                    state->timer_64 = config->wait_20[0] - state->timer_64;
                    func_134E00(object, object->mode_45, 1);
                } else {
                    state->timer_64 -= config->wait_20[0];
                    state->phase_6B = 0;
                    state->timer_64 = config->duration_18[0] - state->timer_64;
                    func_134E00(object, object->mode_45, 2);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            state->speed_3C[i] = 2.0f / (config->duration_18[i] * (2.0f - config->rise_08[i] - config->fall_10[i]));
            state->rise_rate_44[i] = state->speed_3C[i] / (config->duration_18[i] * config->rise_08[i]);
            state->fall_rate_4C[i] = -state->speed_3C[i] / (config->duration_18[i] * config->fall_10[i]);
            state->rise_distance_54[i] = state->speed_3C[i] * 0.5f * config->duration_18[i] * config->rise_08[i];
            state->fall_distance_5C[i] = state->speed_3C[i] * 0.5f * config->duration_18[i] * config->fall_10[i];
        }
    } else {
        state->phase_6B = 1;
        func_134E00(object, object->mode_45, 1);
        state->timer_64 = 0.0f;
    }
    InitLink(&state->link_24, object);
    if (object->class_40->variants_04[object->variant_44].word_14 != 0 || object->class_40->variants_04[object->variant_44].word_0C != 0 || object->class_40->variants_04[object->variant_44].word_10 != 0) {
        flags = GetRegionFlags(object);
        variant = &object->class_40->variants_04[object->variant_44];
        if (variant->id_20 == 0x93C7C4C6 || (variant->id_20 == 0x7808F395 && state->has_start_69)) {
            flags |= 0x1000;
            object->flags_64 |= 0x1000;
        }
        InsertLink(&state->link_24, flags);
    }
    if (LengthSquared((Vec3 *)&object->side_00) > 1.01f || LengthSquared((Vec3 *)&object->up_10) > 1.01f || LengthSquared((Vec3 *)&object->forward_20) > 1.01f)
        object->flags_64 |= 0x800000;
    return 1;
}
