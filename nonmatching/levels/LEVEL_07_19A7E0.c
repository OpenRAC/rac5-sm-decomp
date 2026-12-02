/* USA LEVEL_07.REL 0x19A7E0.
 * Profile pinned linked 756/772 bytes.
 * 186 differing words, starting at +0x0.
 * Next trial. Compare the two position writes and the lifetime of the
 * reference/delta vector through fptoui, with the effect setup source as the
 * record control.
 */

typedef struct {
    float v[3];
} Vec3;

typedef struct {
    float v[4];
} Vec4;

typedef struct {
    float height, width, top_width, size;
} GuardBeamSettings;

typedef struct {
    unsigned int slot_count;
    int word04, word08;
    float x_min, x_max;
    char pad14[0x10];
    float y_min, y_max;
    char pad2C[8];
    float length_min, length_max;
} EffectSettings;

typedef struct {
    char pad0[0x3C];
    unsigned char hidden;
    char pad3D[3];
} BeamEffect;

typedef struct Voice Voice;
typedef struct Obj Obj;

typedef struct {
    char pad0[8];
    Vec3 starts[4];
    BeamEffect beams[4];
    Voice *voice;
    unsigned char near;
} GuardBeamState;

typedef struct {
    Vec4 right, up, forward, origin;
    char pad40[6];
    unsigned char initialized;
    char pad47[0x0D];
    GuardBeamSettings *settings;
    GuardBeamState *state;
    char pad5C[0x1B];
    unsigned char range;
} GuardBeam;

typedef struct {
    char pad0[0x14];
    float f14, f18, f1C, f20;
} Sound;

extern EffectSettings D_0021D000;
extern int D_0021D050;
extern Sound *D_0021D054;
extern int func_1EF048(float, BeamEffect *, EffectSettings *, int, int, float *, int);
extern void func_01A9F0(Vec4 *);
extern unsigned int func_1FF5F0(float);
extern void func_082B38(Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern void func_082CA0(char *);

void func_19A7E0(GuardBeam *actor)
{
    GuardBeamSettings *settings = actor->settings;
    GuardBeamState *state = actor->state;
    Vec4 reference;
    float x, y, z, distance2;
    unsigned int i, range;
    int near;

    if (actor->initialized == 0) {
        for (i = 0; i < 4; ++i) {
            Vec3 *start = &state->starts[i];
            float fraction = (float)i * 0.25f;
            float width = (settings->top_width - settings->width) * fraction + settings->width;
            float side = -width;
            float height;

            start->v[0] = actor->origin.v[0] + actor->right.v[0] * side;
            start->v[1] = actor->origin.v[1] + actor->right.v[1] * side;
            start->v[2] = actor->origin.v[2] + actor->right.v[2] * side;
            height = fraction * settings->height;
            start->v[0] += actor->up.v[0] * height;
            start->v[1] += actor->up.v[1] * height;
            start->v[2] += actor->up.v[2] * height;
            func_1EF048(width + width, &state->beams[i], &D_0021D000,
                        D_0021D050, (int)start, actor->right.v, (int)actor->up.v);
            state->beams[i].hidden = 1;
        }
        actor->initialized = 1;
    }

    func_01A9F0(&reference);
    range = actor->range;
    x = reference.v[0] - actor->origin.v[0];
    y = reference.v[1] - actor->origin.v[1];
    z = reference.v[2] - actor->origin.v[2];
    distance2 = x * x + y * y + z * z;
    near = func_1FF5F0(distance2) < range * range;
    if (state->near == 0) {
        if (near) {
            for (i = 0; i < 4; ++i) {
                state->beams[i].hidden = 0;
            }
            state->near = 1;
        }
    } else if (!near) {
        for (i = 0; i < 4; ++i) {
            state->beams[i].hidden = 1;
        }
        state->near = 0;
    }
    if (near) {
        if (state->voice == 0 && distance2 <= 64.0f) {
            Sound *sound = D_0021D054;
            if (sound) {
                func_082B38((Obj *)actor, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                            sound->f14, sound->f18, sound->f1C, sound->f20);
            }
        }
    } else if (state->voice) {
        func_082CA0((char *)state->voice);
    }
}
