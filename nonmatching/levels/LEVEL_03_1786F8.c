/*
 * USA LEVEL_03.REL 1786F8 with GCC -O2 -G0. The isolated representative link
 * is 660/708 bytes with 165 word differences, first at +0x4. Resolve the
 * lifetime of the published basis pointer, then review aggregate layout and
 * recover per-module local callee and data bindings before a strict
 * comparison.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 first, second, forward; } Basis;

typedef struct {
    Vec3 start;
    Vec3 end;
    char pad18[0x18];
    Basis *basis;
} LineEmitter;

typedef struct { Vec3 start, end; } Endpoints;
typedef struct Emitter Emitter;
typedef struct ParticleStyle ParticleStyle;

typedef struct {
    char pad00[0x18];
    Emitter *trail;
    Emitter *sparks;
} Emitters;

extern Emitters D_003B0D78;
extern LineEmitter D_00220118;
extern ParticleStyle D_00220150;
extern Endpoints D_00220198;
extern Vec3 D_0023B180;
extern Vec3 D_0023B190;
extern Vec3 D_0023B1A0;

extern void func_125260(Vec3 *first, Vec3 *second, Vec3 *forward, Vec3 *up, Vec3 *alternate);
extern void func_123DF0(Vec3 *out, Basis *basis, Vec3 *offset);
extern void func_0FBF98(float start, float step, Emitter *emitter, LineEmitter *line, int count);
extern void func_1FD868(float start, float step, Emitter *emitter, ParticleStyle *style,
                        Endpoints *ends, Vec3 *direction, int count);
extern float floorf(float value);

static __inline__ void add_offset(Vec3 *out, const Vec3 *point, const Vec3 *offset)
{
    out->x = point->x + offset->x;
    out->y = point->y + offset->y;
    out->z = point->z + offset->z;
}

void func_1786F8(float *phase, Vec3 *reference, Vec3 *start, Vec3 *end, Vec3 *forward)
{
    Basis basis;
    Vec3 offset;
    Vec3 direction;
    Emitter *emitter;
    float old_phase;
    float next_phase;
    float count;
    const float trail_step = 0.19999998807907104f;

    func_125260(&basis.first, &basis.second, forward,
                (Vec3 *)((char *)reference + 0x10), reference);
    basis.forward.x = forward->x;
    basis.forward.z = forward->z;
    basis.forward.y = forward->y;

    func_123DF0(&offset, &basis, &D_0023B180);
    emitter = D_003B0D78.trail;
    add_offset(&D_00220118.start, start, &offset);
    add_offset(&D_00220118.end, end, &offset);
    D_00220118.basis = &basis;

    old_phase = phase[0];
    next_phase = old_phase + 5.0000004768371582f;
    count = floorf(next_phase);
    if (count > 0.0f) {
        func_0FBF98((1.0f - old_phase) * trail_step, trail_step, emitter, &D_00220118, (int)count);
        next_phase -= count;
    }
    phase[0] = next_phase;

    func_123DF0(&offset, &basis, &D_0023B190);
    add_offset(&D_00220198.start, start, &offset);
    add_offset(&D_00220198.end, end, &offset);
    func_123DF0(&direction, &basis, &D_0023B1A0);

    emitter = D_003B0D78.sparks;
    old_phase = phase[1];
    next_phase = old_phase + 1.0f;
    count = floorf(next_phase);
    if (count > 0.0f) {
        func_1FD868(1.0f - old_phase, 1.0f, emitter, &D_00220150,
                    &D_00220198, &direction, (int)count);
        next_phase -= count;
    }
    phase[1] = next_phase;
}
