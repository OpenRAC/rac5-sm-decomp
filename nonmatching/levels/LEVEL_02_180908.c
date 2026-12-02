/*
 * USA LEVEL_02.REL 180908 with GCC -O2 -G0. The isolated representative link
 * is 456/632 bytes with 156 word differences, first at +0x0. Recover the
 * aggregate layout and scheduling around the seventh argument to 09F040, then
 * retest the named memset offset.
 */

typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0xC];
    float lateral_scale;
    float depth_scale;
} Record;

typedef struct {
    char pad00[0x54];
    Record *record;
    float *rate;
} Obj;

typedef struct {
    float phase;
    float weight;
} EmissionPhase;

typedef struct {
    int mode;
    Vec3 *vectors;
    EmissionPhase phase;
    EmissionPhase tuning;
    unsigned int color;
} EmissionArgs;

extern Vec3 D_0022CE08;
extern Vec3 D_0022CE18;
extern Vec3 D_0022CE28;
extern EmissionPhase D_00237C38;
extern int D_0021C924;
extern int D_003ADBD8;
extern unsigned int D_0020B434;
extern int D_002B3B28[];
extern int D_002B3B30[];
extern int D_002B3B38[];
extern void *clear_memory(void *dest, int fill, unsigned int size) __asm__("memset");
extern int rand(void);
extern int func_09F040(int owner, int event, int resource, int mode, int flags,
                       EmissionArgs *args, unsigned int slot);

static __inline__ void scale_vector(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void func_180908(Obj *self, float *base, float t, float frac, int index)
{
    Record *record = self->record;
    Vec3 vectors[4];
    EmissionPhase phase;
    EmissionArgs args;
    int owner, resource;

    vectors[3].x = base[0];
    vectors[3].y = t + (float)index * *self->rate;
    vectors[3].z = base[2];
    scale_vector(&vectors[2], &D_0022CE08, record->depth_scale);
    scale_vector(&vectors[0], &D_0022CE28, record->lateral_scale);
    scale_vector(&vectors[1], &D_0022CE18, record->lateral_scale);

    clear_memory(&phase, 0, sizeof(phase));
    phase.phase = (float)rand() * 4.6566128730773926e-10f;
    args.mode = 15;
    args.vectors = vectors;
    args.phase = phase;
    args.tuning = D_00237C38;
    args.color = ((unsigned int)(int)(frac * 127.0f) << 24) | 0x00FFFFFF;

    owner = D_0021C924;
    resource = D_003ADBD8;
    D_0020B434 = ~0u;
    if (D_0020B434 & 1) {
        D_002B3B28[0] = 0;
        D_002B3B30[0] = 0;
        D_002B3B38[0] = -1;
        func_09F040(owner, 0x42, resource, 0, 0, &args, 0);
    }
}
