/* USA LEVEL_22:0x1111C8. Advances two effect phases and submits a
 * scaled transform, offset record, and packed color to the display list.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct {
    Vec3 x, y, z, position;
} CompactMatrix;
typedef struct { float x, y; } Vec2;
typedef struct {
    unsigned int fields;
    CompactMatrix *matrix;
    Vec2 offsets[2];
    unsigned int color;
} DrawRecord;
typedef struct {
    char pad00[0x1d0];
    float phase[2];
    char pad1d8[0x10];
    float speed;
    char pad1ec[0x1c];
    float intensity;
} State;
typedef struct {
    float axes[12];
    Vec3 position;
    char pad3c[0x18];
    float *radius;
    State *state;
} Obj;
typedef struct {
    char pad000[0x144];
    unsigned int options;
    char pad148[4];
    unsigned int material;
    unsigned int priority;
} DrawAssets;

extern DrawAssets D_002E7278;
extern unsigned int D_001557F4;
extern unsigned int D_001F21E8[], D_001F21F0[], D_001F21F8[];
extern void *memset(void *, int, unsigned int);
extern float fmodf(float, float);
extern void func_0FFBB0(CompactMatrix *, const Obj *, float, float, float);
extern int func_089630(unsigned int, unsigned int, unsigned int, unsigned char,
                       int, DrawRecord *, unsigned int);

static __inline__ unsigned int PackColor(float phase, float blend)
{
    if (0.4f <= phase) {
        float tail = (phase - 0.4f) / 0.6f;
        float base = (1.0f - tail) * 32.0f;
        unsigned int grey = (unsigned int)(int)(base + tail * 0.0f);
        unsigned int red = (unsigned int)(int)(base + tail * 255.0f);

        return (grey << 24) | (red << 16) | (grey << 8) | grey;
    } else {
        float head = 1.0f - blend;
        float base = blend * 32.0f;
        unsigned int alpha = (unsigned int)(int)(head * 128.0f + base);
        unsigned int gb = (unsigned int)(int)(head * 32.0f + base);
        unsigned int red = (unsigned int)(int)(head * 0.0f + base);

        return (alpha << 24) | (gb << 16) | (gb << 8) | red;
    }
}

void func_1111C8(Obj *obj)
{
    float *radius = obj->radius;
    State *state = obj->state;
    DrawRecord record;
    CompactMatrix matrix;
    Vec2 axis0, axis1;
    int phase;

    memset(&axis0, 0, sizeof(axis0));
    memset(&axis1, 0, sizeof(axis1));
    if (!radius || !state || state->intensity <= 0.0f)
        return;
    if (85.0f < state->speed)
        state->intensity *= (100.0f - state->speed) / 15.0f;
    for (phase = 0; phase < 2; ++phase) {
        float ratio, limit, scale, blend;
        unsigned int color, alpha;

        state->phase[phase] += 0.03333333507180214f;
        state->phase[phase] = fmodf(state->phase[phase], 5.0f);
        ratio = state->phase[phase] / 5.0f;
        blend = ratio / 0.4f;
        limit = (blend + 0.0f) + __builtin_fabsf(0.0f - blend);
        limit = ((limit + 2.0f) - __builtin_fabsf(2.0f - limit)) * 0.25f;
        scale = (*radius - 1.5f) * limit + 1.5f;
        color = PackColor(ratio, blend);
        alpha = (unsigned int)(int)((float)(color >> 24) * state->intensity);
        color = (color & 0xffffffu) | (alpha << 24);

        func_0FFBB0(&matrix, obj, scale, scale, scale);
        matrix.position.x = obj->position.x;
        matrix.position.y = obj->position.y;
        matrix.position.z = obj->position.z;
        record.fields = 15;
        record.matrix = &matrix;
        record.offsets[0] = axis0;
        record.offsets[1] = axis1;
        record.color = color;

        if (D_001557F4 & 1) {
            D_001F21E8[0] = 0;
            D_001F21F0[0] = 0;
            D_001F21F8[0] = ~0u;
            func_089630(D_002E7278.material, D_002E7278.priority, D_002E7278.options,
                        0, 0, &record, 0);
        }
    }
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_22 956/1112 bytes, 277 differing words, first at +0x0.
 * LEVEL_23 956/1112 bytes, 277 differing words, first at +0x0.
 * Reopening condition
 * Audit the two named memset calls on the candidate and then recover
 * aggregate-copy lowering and the 0/1 draw-context loop.
 */
