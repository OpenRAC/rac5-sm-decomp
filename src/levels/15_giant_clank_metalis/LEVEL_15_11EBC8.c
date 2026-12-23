/* RAC5 role
 * Symbol: func_11EBC8
 * Name: UpdateGiantClankLaser
 * Kind: descriptive
 * Subsystem: Giant Clank / Laser weapon
 * Confidence: high
 * Behavior: Runs one laser for a frame. The state machine charges it, grows
 *   the beam, holds it or fades it out; then the texture offsets scroll, every
 *   layer of the beam is drawn as a scaled mesh between the origin and the
 *   target, and the trail and the two flares at the end are drawn. When the
 *   end of the beam has moved over the ship and the damage timer has run out,
 *   it plays an effect and a sound at the hit, damages the ship and restarts
 *   the timer.
 * Evidence: func_07C908 draws the layers, func_11DEA8 the trail, func_0E27C0
 *   tests a swept sphere against D_002ECBA8 and func_137228 applies the damage
 *   record of the settings. The same function in OpenRAC/rac-sac-decomp is
 *   named GCSLASER_Update.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11EBC8, LEVEL_21.REL + 0x11EBC8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11EBC8 */
typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 basis;
    VEC3 position;
} MATRIX43;

typedef struct UV {
    float u, v;
} UV;

typedef struct MU_OscillatorVector {
    float x, y;
} MU_OscillatorVector;

typedef struct GCS_HitInfo {
    int unk_00;                             /* 0x00 */
    float damage;                           /* 0x04 */
} GCS_HitInfo;

typedef struct GCSLASER_Layer {
    int unk_00;                             /* 0x00 */
    unsigned int flags;                     /* 0x04 */
    UV tiling;                              /* 0x08 */
    UV scroll;                              /* 0x10 */
    float radius;                           /* 0x18 */
    unsigned int texture;                   /* 0x1C */
} GCSLASER_Layer;

typedef struct FLARE_ClusterConfig {
    char pad_00[0x4C];
} FLARE_ClusterConfig;

typedef struct FLARE_Cluster {
    char pad_00[0x18];
} FLARE_Cluster;

typedef struct GCSLASER_Config {
    char pad_000[0xC];
    float radius;                           /* 0x00C */
    float damageInterval;                   /* 0x010 */
    GCS_HitInfo hitInfo;                    /* 0x014 */
    const GCSLASER_Layer *layers;           /* 0x01C */
    int layerCount;                         /* 0x020 */
    char pad_024[0x4];
    UV scrollSpeed;                         /* 0x028 */
    float width;                            /* 0x030 */
    UV scrollPeriod;                        /* 0x034 */
    char pad_03C[0x28];
    float trailSpeed;                       /* 0x064 */
    char pad_068[0xC];
    unsigned int flareTexture;              /* 0x074 */
    char pad_078[0x4];
    FLARE_ClusterConfig flares[2];          /* 0x07C */
    float chargeSpeed;                      /* 0x114 */
    float growSpeed;                        /* 0x118 */
    float fadeSpeed;                        /* 0x11C */
} GCSLASER_Config;

typedef struct GCSLASER_Type {
    const GCSLASER_Config *config;          /* 0x00 */
    const struct DRAW_VertexUVPos *vertices; /* 0x04 */
    unsigned int vertexCount;               /* 0x08 */
} GCSLASER_Type;

typedef struct GCSLASER_Instance {
    UV scroll;                              /* 0x00 */
    MU_OscillatorVector sway[3];            /* 0x08 */
    MU_OscillatorVector swayStep[3];        /* 0x20 */
    char pad_38[0x18];
    int trail;                              /* 0x50 */
    float trailScroll;                      /* 0x54 */
    FLARE_Cluster flares[2];                /* 0x58 */
    VEC3 target;                            /* 0x88 */
    VEC3 lastTarget;                        /* 0x94 */
    int state;                              /* 0xA0 */
    float progress;                         /* 0xA4 */
    float damageTimer;                      /* 0xA8 */
} GCSLASER_Instance;

typedef struct DrawSettings {
    unsigned int flags;                     /* 0x00 */
    const MATRIX43 *transform;              /* 0x04 */
    UV offset;                              /* 0x08 */
    UV tiling;                              /* 0x10 */
    unsigned int texture;                   /* 0x18 */
} DrawSettings;

typedef struct SoundGroup {
    int unk_00[4];
    float range;                            /* 0x10 */
} SoundGroup;

typedef struct SoundInfo {
    int unk_00[2];
    float pitch;                            /* 0x08 */
    float innerRange;                       /* 0x0C */
    float outerRange;                       /* 0x10 */
    int unk_14[5];
    float volume;                           /* 0x28 */
} SoundInfo;

typedef struct Listener {
    MATRIX43 matrix;                        /* 0x00 */
    VEC3 position;                          /* 0x30 */
} Listener;

extern int D_0014B0F4;
extern int D_001B4668[1];
extern int D_001B4670[1];
extern int D_001B4678[1];
extern VEC3 D_002ECBA8;
extern Listener D_00177D78;
extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];

extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern void func_0EB9C8(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *upHint, const VEC3 *fallback);
extern void func_0ECBF0(MATRIX3 *out, int op, const MATRIX3 *m, float x, float y, float z);
extern int func_07C908(const void *vertices, int count, int texture, int blend, int mode, const DrawSettings *settings,
    unsigned int view);
extern int func_11DEA8(const GCSLASER_Instance *self, const VEC3 *direction, float length,
    const GCSLASER_Config *config, float fade, const MATRIX3 *basis);
extern void func_0D0450(FLARE_Cluster *flares, const FLARE_ClusterConfig *configs, int count);
extern int func_0D0500(int layer, int count);
extern void *func_0D0728(int vertices, const FLARE_Cluster *flares, const FLARE_ClusterConfig *configs, int count,
    float fade, const VEC3 *up, const VEC3 *left, const VEC3 *forward, const VEC3 *position);
extern void func_0D0598(int layer, int count, unsigned int texture);
extern int func_0E27C0(float *hitAt, const VEC3 *center, float radius, const VEC3 *start, const VEC3 *direction,
    float length, float capsuleRadius);
extern void func_114BB0(unsigned int id, const VEC3 *position);
extern void func_137228(const VEC3 *position, const VEC3 *direction, const GCS_HitInfo *info);
extern void *func_12B2C0(int sound, SoundGroup *group, const VEC3 *pos, void *link, float innerRange,
    float outerRange, float volume, float pitch);

static __inline__ void UV_Multiply(UV *out, const UV *a, const UV *b)
{
    out->u = a->u * b->u;
    out->v = a->v * b->v;
}

static __inline__ void UV_ScaleV(UV *out, const UV *in, float scale)
{
    out->u = in->u;
    out->v = in->v * scale;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = (a->x + b->x) * 0.5f;
    out->y = (a->y + b->y) * 0.5f;
    out->z = (a->z + b->z) * 0.5f;
}

static __inline__ float VEC_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Writes the unit vector and returns the length. */
static __inline__ float VEC_Normalize(VEC3 *out, const VEC3 *v)
{
    float square = VEC_Dot(v, v);
    float length = sqrtf(square);

    VEC_Scale(out, v, 1.0f / length);
    return length;
}

static __inline__ const VEC3 *Left(const MATRIX3 *m)
{
    return &m->row[1];
}

static __inline__ const VEC3 *Forward(const MATRIX3 *m)
{
    return &m->row[2];
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX3 *out, const VEC3 *forward, const VEC3 *upHint,
    const VEC3 *fallback)
{
    func_0EB9C8(&out->row[0], &out->row[1], forward, upHint, fallback);
    VEC_Copy(&out->row[2], forward);
}

/* Turns each oscillator by its own step. */
static __inline__ void UpdateOscillators(MU_OscillatorVector *value,
    const MU_OscillatorVector *end, const MU_OscillatorVector *step)
{
    do {
        float x = step->x * value->x - step->y * value->y;
        float y = step->x * value->y + step->y * value->x;

        value->x = x;
        value->y = y;
        value++;
        step++;
    } while (value != end);
}

static __inline__ void Submit(const void *vertices, int count, int texture, const DrawSettings *settings,
    unsigned int view)
{
    D_001B4668[view] = 0;
    D_001B4670[view] = 0;
    D_001B4678[view] = -1;
    func_07C908(vertices, count, texture, 0, 0, settings, view);
}

static __inline__ void DrawMesh(const void *vertices, int count, int texture, const DrawSettings *settings)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int active = D_0014B0F4 & (1 << i);

        if (active)
            Submit(vertices, count, texture, settings, i);
    }
}

static __inline__ void DrawVertices(const void *vertices, int count, const MATRIX43 *matrix, const UV *offset,
    const UV *tiling, unsigned int texture, unsigned int flags)
{
    DrawSettings settings;

    settings.flags = 15;
    settings.transform = matrix;
    settings.offset = *offset;
    settings.tiling = *tiling;
    settings.texture = texture;
    DrawMesh(vertices, count, flags, &settings);
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Play(int sound, SoundGroup *group, const VEC3 *pos, void *link)
{
    SoundInfo *info = &D_0015D5C8[sound];

    func_12B2C0(sound, group, pos, link, info->innerRange, info->outerRange, info->volume, info->pitch);
}

/* Plays a sound at a position when the listener is near enough. */
static __inline__ void PlaySoundAt(int sound, const VEC3 *pos)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];
    float distance = DistanceSquared(&listener->position, pos);

    if (!(distance > group->range))
        Play(sound, group, pos, 0);
}

/* Draws the flares where the beam ends. */
static __inline__ void DrawFlares(GCSLASER_Instance *self, const GCSLASER_Config *config,
    const VEC3 *origin, const VEC3 *beam, float reach, float fade,
    const VEC3 *up, const VEC3 *left, const VEC3 *forward)
{
    VEC3 end;
    unsigned int texture;
    int vertices;

    VEC_AddScaled(&end, origin, beam, reach);
    func_0D0450(self->flares, config->flares, 2);
    texture = config->flareTexture;
    vertices = func_0D0500(1, 2);
    if (vertices != 0) {
        func_0D0728(
            vertices, self->flares, config->flares, 2, fade, up, left, forward, &end);
        func_0D0598(1, 2, texture);
    }
}

void func_11EBC8(
    GCSLASER_Instance *self, const GCSLASER_Type *type, const VEC3 *origin, const MATRIX3 *camera)
{
    const GCSLASER_Config *config = type->config;
    float reach = 1.0f;
    float fade = 1.0f;
    float length;
    float sweep;
    int swept;
    VEC3 beam;
    VEC3 direction;
    MATRIX3 basis;

    switch (self->state) {
    case 0:
        return;
    case 1:
        self->progress += config->chargeSpeed;
        if (self->progress < 1.0f) {
            reach = 0.0f;
            break;
        }
        self->progress = 0.0f;
        self->state = 2;
        /* fall through */
    case 2:
        self->progress += config->growSpeed;
        if (self->progress < 1.0f) {
            reach = self->progress;
        } else {
            self->state = 3;
        }
        break;
    case 3:
        break;
    case 4:
        self->progress += config->fadeSpeed;
        if (!(self->progress < 1.0f)) {
            self->state = 0;
            return;
        }
        fade = 1.0f - self->progress;
        break;
    }

    {
        float width = config->width * fade;

        self->scroll.u = fmodf(self->scroll.u + config->scrollSpeed.u, config->scrollPeriod.u);
        self->scroll.v = fmodf(self->scroll.v + config->scrollSpeed.v, config->scrollPeriod.v);
        self->trailScroll = fmodf(self->trailScroll + config->trailSpeed, 1.0f);

        {
            const struct DRAW_VertexUVPos *vertices = type->vertices;
            unsigned int vertexCount = type->vertexCount;
            const GCSLASER_Layer *layers = config->layers;

            VEC_Sub(&beam, &self->target, origin);
            length = VEC_Normalize(&direction, &beam);
            MakeLookAt(&basis, &direction, &camera->row[1], &camera->row[0]);
            {
                float halfLength = reach * 0.5f * length;
                int layerCount = config->layerCount;
                int i;

                for (i = 0; i < layerCount; i++) {
                    const GCSLASER_Layer *layer = &layers[i];
                    UV offset;
                    UV tiling;
                    MATRIX43 matrix;
                    float radius = layer->radius * width;

                    UV_Multiply(&offset, &self->scroll, &layer->scroll);
                    UV_ScaleV(&tiling, &layer->tiling, halfLength);
                    func_0ECBF0(&matrix.basis, 0, &basis,
                        radius, radius, halfLength);
                    VEC_AddScaled(&matrix.position, origin, &basis.row[2], halfLength);
                    DrawVertices(vertices, vertexCount, &matrix, &offset, &tiling, layer->texture, layer->flags);
                }
            }
        }
    }

    UpdateOscillators(self->sway, &self->sway[3], self->swayStep);

    {
        VEC3 path;
        VEC3 pathDirection;

        VEC_Sub(&path, &self->target, &self->lastTarget);
        sweep = VEC_Length(&path);
        if (sweep > 0.00048828125f) {
            VEC_Scale(&pathDirection, &path, 1.0f / sweep);
            swept = 1;
            self->trail = func_11DEA8(
                self, &pathDirection, sweep, config, fade, &basis);
        } else {
            swept = 0;
        }

        DrawFlares(self, config, origin, &beam, reach, fade,
            &basis.row[0], Left(&basis), Forward(&basis));

        self->damageTimer -= 1.0f;
        if (swept && self->damageTimer <= 0.0f) {
            VEC3 start;
            float skipped = sweep * (1.0f - fade);
            float hitAt;

            VEC_AddScaled(&start, &self->lastTarget, &pathDirection, skipped);
            if (func_0E27C0(&hitAt, &D_002ECBA8, 0.0f, &start,
                    &pathDirection, sweep - skipped, config->radius)) {
                VEC3 hit;
                VEC3 middle;

                VEC_AddScaled(&hit, &start, &pathDirection, hitAt);
                VEC_Middle(&middle, &hit, &D_002ECBA8);
                func_114BB0(10, &middle);
                PlaySoundAt(0x27, &middle);
                func_137228(&hit, &pathDirection, &config->hitInfo);
                self->damageTimer = config->damageInterval;
            }
        }
    }
}
