/* RAC5 role
 * Symbol: func_0E80D8
 * Name: UpdateBeamEffect
 * Kind: descriptive
 * Subsystem: Effects / Beams
 * Confidence: medium
 * Behavior: Advances a beam effect between two points: without a state
 *   record it takes one from the stream of the beam and gives its three
 *   channels random start phases. It places the glow record at the end point
 *   and lets three particle channels emit along the segment, with a count that
 *   grows with the length and a fraction that is kept for the next call. It
 *   returns the state record, or null when none was free.
 * Evidence: func_099498 is the stream allocator, func_090580 is the particle
 *   emit call that returns the new records, and each channel keeps the part
 *   after the decimal point of rate times length plus phase. The three channel
 *   calls get the count, the first position and the step. That the shape is a
 *   beam is inferred from the segment.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0E80D8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0E80D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float min_length_00;
    float rate_04;
    float size_08[4];
    char profile_18[0x28];
    float step_40;
    float rate_44;
    float size_48[4];
    char profile_58[0x2C];
    float step_84;
    float rate_88;
    float size_8C[2];
    char pad_94[4];
    char profile_98[0x38];
    char motion_D0[0x1C];
    float step_EC;
    char glow_F0[4];
} Config;

typedef struct {
    char stream_00[0x1C];
    int emitter_1C;
    int emitter_20;
    int emitter_24;
    int glow_28;
    Config *config_2C;
} Beam;

typedef struct {
    float pad_00;
    unsigned char mode_04;
    char pad_05[3];
    float phase_08;
    float phase_0C;
    float phase_10;
} State;

typedef struct {
    float scale_00;
    Vec3 pos_04;
    char *profile_10;
} Glow;

typedef struct {
    Vec3 from;
    Vec3 to;
    float size_18;
    float size_1C;
    float size_20;
    float size_24;
    int color_28;
    char *profile_2C;
} Streak;

typedef struct {
    Vec3 from;
    Vec3 to;
    float size_18;
    float size_1C;
    float size_20;
    float size_24;
    float angle_lo_28;
    float angle_hi_2C;
    int color_30;
    char *profile_34;
} Spray;

typedef struct {
    Vec3 from;
    Vec3 to;
    float size_18;
    float size_1C;
    char *profile_20;
    char *motion_24;
} Drift;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float floorf(float x);
extern State *func_099498(int *count, Beam *stream, int requested);
extern Glow *func_090580(int *count, int emitter, int requested);
extern void func_0DE178(int emitter, Streak *streak, int count, float first, float step);
extern void func_0F5310(int emitter, Spray *spray, int count, float first, float step);
extern void func_0F2E50(int emitter, Drift *drift, int count, float first, float step);

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566123e-10f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Distance(Vec3 *a, Vec3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return Sqrt(x * x + y * y + z * z);
}

/* The larger of two values, without a branch. */
static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

State *func_0E80D8(Beam *beam, Vec3 *from, Vec3 *to, int color, State *state)
{
    Config *config = beam->config_2C;
    int count;
    int glow_count;
    float length;
    float inverse;

    if (state == 0) {
        state = func_099498(&count, beam, 1);
        if (count == 0) {
            return 0;
        }
        state->phase_08 = Random();
        state->phase_0C = Random();
        state->phase_10 = Random();
        state->mode_04 = 0;
    }
    length = Max(Distance(from, to), config->min_length_00);
    inverse = 1.0f / length;
    if (beam->glow_28 != -1) {
        char *profile = config->glow_F0;
        Glow *glow = func_090580(&glow_count, beam->glow_28, 1);

        if (glow_count != 0) {
            glow->scale_00 = 1.0f;
            glow->pos_04 = *to;
            glow->profile_10 = profile;
        }
    }
    {
        Streak streak;
        float step = config->step_40 * inverse;
        float amount = config->rate_04 * length;
        int emitter = beam->emitter_1C;
        float start;
        float total;
        float whole;

        streak.size_18 = config->size_08[0];
        streak.size_1C = config->size_08[1];
        streak.profile_2C = config->profile_18;
        streak.from = *from;
        streak.to = *to;
        streak.size_20 = config->size_08[2];
        streak.size_24 = config->size_08[3];
        streak.color_28 = color;
        start = state->phase_08;
        total = start + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            func_0DE178(emitter, &streak, (int)whole, (1.0f - start) * step, step);
            state->phase_08 = total - whole;
        } else {
            state->phase_08 = total;
        }
    }
    {
        Spray spray;
        float step = config->step_84 * inverse;
        float amount = config->rate_44 * length;
        int emitter = beam->emitter_20;
        float start;
        float total;
        float whole;

        spray.size_18 = config->size_48[0];
        spray.size_1C = config->size_48[1];
        spray.profile_34 = config->profile_58;
        spray.from = *from;
        spray.to = *to;
        spray.size_20 = config->size_48[2];
        spray.size_24 = config->size_48[3];
        spray.angle_lo_28 = -3.1415927f;
        spray.angle_hi_2C = 3.1415927f;
        spray.color_30 = color;
        start = state->phase_0C;
        total = start + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            func_0F5310(emitter, &spray, (int)whole, (1.0f - start) * step, step);
            state->phase_0C = total - whole;
        } else {
            state->phase_0C = total;
        }
    }
    {
        Drift drift;
        float step = config->step_EC * inverse;
        float amount = config->rate_88 * length;
        int emitter = beam->emitter_24;
        float start;
        float total;
        float whole;

        drift.size_18 = config->size_8C[0];
        drift.size_1C = config->size_8C[1];
        drift.profile_20 = config->profile_98;
        drift.motion_24 = config->motion_D0;
        drift.from = *from;
        drift.to = *to;
        start = state->phase_10;
        total = start + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            func_0F2E50(emitter, &drift, (int)whole, (1.0f - start) * step, step);
            state->phase_10 = total - whole;
        } else {
            state->phase_10 = total;
        }
    }
    return state;
}
