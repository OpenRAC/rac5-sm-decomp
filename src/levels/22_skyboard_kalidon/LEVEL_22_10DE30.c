/* RAC5 role
 * Symbol: func_10DE30
 * Name: UpdateAirRaceBarrier
 * Kind: descriptive
 * Subsystem: Air race / Moving barrier
 * Confidence: high
 * Behavior: Updates a moving barrier of the air race by one frame. While it
 *   waits it changes to the moving state when the wait time of the stroke is
 *   over. While it moves it computes its place between the two ends from a
 *   rise, a run and a fall phase, writes the position, changes back to the
 *   waiting state at the end and, for one model, tests a hit on the player. A
 *   barrier with an end marker is also turned about its own axis. When it
 *   moved, its bounds are filed again in one of the two collision grids.
 * Evidence: The function is the update slot of the class AirRaceBarrier and
 *   uses the speeds and distances that the activate function LEVEL_22:0x10D7B0
 *   prepares. func_10E2E0 is the state change, func_10E580 the hit test,
 *   func_0FCF78 builds the rotation, func_0742F0 computes the bounds and
 *   func_086340 inserts them in D_001812F8.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10DE30; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10DE30 */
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

typedef struct Matrix {
    Vec4 rows[4];
} Matrix;

extern Grid D_001812F8[];
extern Vec3 D_001752D8;

extern void func_10E2E0(Object *object, unsigned char previous, unsigned char next);
extern void func_10E580(Object *object);
extern void func_0FCF78(Matrix *out, const Vec3 *axis, float angle);
extern void func_0FD6F8(void *out, const void *a, const Matrix *b);
extern int func_0742F0(void *low, void *high, void *object);
extern void func_086340(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Lerp(Vec3 *d, const Vec3 *a, const Vec3 *b, float t)
{
    float u = 1.0f - t;

    d->x = a->x * u + b->x * t;
    d->y = a->y * u + b->y * t;
    d->z = a->z * u + b->z * t;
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

static inline void RemoveLink(Link *link)
{
    if (link->previous_14) {
        link->previous_14->next_00 = link->next_00;
        if (link->next_00)
            link->next_00->previous_14 = link->previous_14;
        link->previous_14 = 0;
    }
}

static inline void FileLink(Link *link, Vec4 *low, Vec4 *high, int wide, unsigned int flags)
{
    RemoveLink(link);
    link->region_0F = wide;
    func_086340(&D_001812F8[wide], link, low, high, flags);
}

static inline void MoveLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0742F0(&low, &high, link->owner_10))
        FileLink(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveLink(link);
}

static inline float GetProgress(const State *state, const Config *config)
{
    float fraction = state->timer_64 / config->duration_18[state->phase_6B];
    float time;

    if (fraction < config->rise_08[state->phase_6B])
        return state->rise_rate_44[state->phase_6B] * 0.5f * state->timer_64 * state->timer_64;
    if (fraction < 1.0f - config->fall_10[state->phase_6B]) {
        time = state->timer_64 - config->rise_08[state->phase_6B] * config->duration_18[state->phase_6B];
        time *= state->speed_3C[state->phase_6B];
        time += state->rise_distance_54[state->phase_6B];
        return time;
    }
    time = state->timer_64 - (1.0f - config->fall_10[state->phase_6B]) * config->duration_18[state->phase_6B];
    time *= (state->speed_3C[state->phase_6B] + state->fall_rate_4C[state->phase_6B] * 0.5f * time);
    time += 1.0f - state->fall_distance_5C[state->phase_6B];
    return time;
}

static inline void Spin(Object *object, const State *state, const Config *config)
{
    Matrix turn;
    Vec3 position;

    func_0FCF78(&turn, &state->direction_18, 0.033333335f / config->period_28[state->phase_6B]);
    Copy(&position, (Vec3 *)&object->position_30);
    Copy((Vec3 *)&object->position_30, &D_001752D8);
    func_0FD6F8(object, object, &turn);
    Copy((Vec3 *)&object->position_30, &position);
}

void func_10DE30(Object *object)
{
    State *state = object->state_58;
    Config *config = object->config_54;
    int moved = 0;

    state->timer_64 += 0.033333335f;
    switch (object->mode_45) {
    case 1:
        if (state->has_start_69 && state->timer_64 >= config->wait_20[state->phase_6B])
            func_10E2E0(object, 1, 2);
        break;
    case 2:
        if (state->timer_64 < config->duration_18[state->phase_6B]) {
            float progress = GetProgress(state, config);

            if (state->phase_6B == 0)
                Lerp((Vec3 *)&object->position_30, &state->origin_00, &state->start_0C, progress);
            else
                Lerp((Vec3 *)&object->position_30, &state->start_0C, &state->origin_00, progress);
        } else {
            Copy((Vec3 *)&object->position_30, state->phase_6B ? &state->origin_00 : &state->start_0C);
            func_10E2E0(object, object->mode_45, 1);
        }
        moved = 1;
        if (object->class_40->variants_04[object->variant_44].id_20 == 0x7808F395)
            func_10E580(object);
        break;
    default:
        state->timer_64 = 0.0f;
        break;
    }
    if (state->has_end_68) {
        moved = 1;
        Spin(object, state, config);
    }
    if (moved)
        MoveLink(&state->link_24, GetRegionFlags(object));
}
