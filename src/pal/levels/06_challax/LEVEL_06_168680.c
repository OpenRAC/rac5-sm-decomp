/* RAC5 role
 * Symbol: func_168680
 * Name: EmitWeaponTrails
 * Kind: descriptive
 * Subsystem: Effects / Weapon trails
 * Confidence: medium
 * Behavior: Emits two particle trails along the segment between two points.
 *   It builds a basis from the forward direction and the frame's up axis,
 *   moves both segment ends by a constant offset turned into that basis, and
 *   advances the two phase accumulators, by 6 for the trail and about 1.2 for the
 *   sparks. When an accumulator passes whole counts, that many particles are
 *   started with their relative start time and step, and the fraction is kept.
 * Evidence: floorf splits the accumulators, and func_0F67C0 and func_1D4120
 *   receive the emitter from D_00382B88, a style block, the segment and the
 *   particle count. func_11D4F0 completes a basis from a forward and an up
 *   axis. Which weapon uses the trails was not checked.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1699D8
 */

/* LEVEL_06.REL:0x1699D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Basis {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct Segment {
    Vec3 start;
    Vec3 end;
} Segment;

typedef struct TrailStyle {
    Segment segment;
    char pad_18[0x18];
    Basis *basis;
} TrailStyle;

typedef struct SparkStyle SparkStyle;
typedef struct Emitter Emitter;

typedef struct Emitters {
    char pad_00[0x18];
    Emitter *trail;
    Emitter *sparks;
} Emitters;

typedef struct SparkArgs {
    SparkStyle *style;
    Segment *segment;
    Vec3 *direction;
} SparkArgs;

typedef struct Frame {
    Vec3 pos;
    float pad_0C;
    Vec3 up;
} Frame;

extern Emitters D_00382B88;
extern TrailStyle D_001F65F8;
extern SparkStyle D_001F6630;
extern Segment D_001F6678;
extern Vec3 D_0020F708;
extern Vec3 D_0020F718;
extern Vec3 D_0020F728;

extern void func_11D4F0(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void func_11C118(Vec3 *out, Basis *basis, Vec3 *offset);
extern void func_0F67C0(Emitter *emitter, TrailStyle *style, int count, float start, float step);
extern void func_1D4120(Emitter *emitter, SparkStyle *style, Segment *segment, Vec3 *direction, int count, float start,
                        float step);
extern float floorf(float value);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void EmitTrail(Emitter *emitter, TrailStyle *style, float *phase, float rate)
{
    float old = *phase;
    float step = 1.0f / rate;
    float next = old + rate;
    float count = floorf(next);

    if (count > 0.0f) {
        func_0F67C0(emitter, style, (int)count, (1.0f - old) * step, step);
        *phase = next - count;
    } else {
        *phase = next;
    }
}

static __inline__ void EmitSparks(Emitter *emitter, const SparkArgs *args, float *phase, float rate)
{
    float old = *phase;
    float step = 1.0f / rate;
    float next = old + rate;
    float count = floorf(next);

    if (count > 0.0f) {
        func_1D4120(emitter, args->style, args->segment, args->direction, (int)count, (1.0f - old) * step, step);
        *phase = next - count;
    } else {
        *phase = next;
    }
}

static __inline__ void MakeBasis(Basis *m, Vec3 *forward, Vec3 *up, Vec3 *alternate)
{
    func_11D4F0(&m->right, &m->up, forward, up, alternate);
    Copy(&m->forward, forward);
}

void func_168680(float *phase, Frame *frame, Vec3 *start, Vec3 *end, Vec3 *forward)
{
    Basis basis;
    Vec3 offset;
    Vec3 direction;
    SparkArgs args;

    MakeBasis(&basis, forward, &frame->up, &frame->pos);
    func_11C118(&offset, &basis, &D_0020F708);
    Add(&D_001F65F8.segment.start, start, &offset);
    Add(&D_001F65F8.segment.end, end, &offset);
    D_001F65F8.basis = &basis;
    EmitTrail(D_00382B88.trail, &D_001F65F8, &phase[0], 6.0f);
    func_11C118(&offset, &basis, &D_0020F718);
    Add(&D_001F6678.start, start, &offset);
    Add(&D_001F6678.end, end, &offset);
    func_11C118(&direction, &basis, &D_0020F728);
    args.style = &D_001F6630;
    args.segment = &D_001F6678;
    args.direction = &direction;
    EmitSparks(D_00382B88.sparks, &args, &phase[1], STEP);
}
