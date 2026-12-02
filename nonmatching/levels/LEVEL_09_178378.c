/* USA LEVEL_09:0x178378. Updates the gadget's visual effects. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix4;

typedef struct {
    char pad00[0xF8];
    int player;
    char padFC[0x4A0];
    Matrix4 *camera;
} Game;

typedef struct {
    Game *game;
    int state;
    float timer;
    unsigned char emit;
    char pad0D[0x0F];
    unsigned char orient;
    char pad1D[3];
    Vec3 normal;
    char pad2C[0x8C];
    Vec3 basis[4];
    float distance;
    char padEC[0xA4];
    float progress;
    float scale;
    Vec3 axes[3];
    Vec3 origin;
    char emission_state[0x30];
    Vec3 old_origin;
    Vec3 old_axis;
    Vec3 new_origin;
    Vec3 new_axis;
    char emissions[0x30];
} Record;

typedef struct {
    Matrix4 transform;
    char pad40[6];
    unsigned char mode;
    char pad47[0x11];
    Record *record;
} Gadget;

typedef struct {
    char pad00[0x3C];
    int level;
    int sparks;
    char pad44[8];
    unsigned char effect_enabled;
    unsigned char alternate_effect;
} GadgetStats;

typedef struct {
    float min_width;
    float distance_limit;
    char pad08[0x1F8];
    unsigned int blend_color;
    unsigned int first_color;
    float first_lo, first_hi;
    unsigned int second_color;
    float second_lo, second_hi;
    int flags;
    float emission_scale;
    char pad224[0x2C];
} Settings;

typedef struct {
    int unused;
    int state;
    float scale;
    float step;
    char particle_data[0x190];
} ParticleDefinition;

extern Settings D_0037D678[4];
extern Vec3 D_0020B428;
extern Vec3 D_0020B438;
extern Vec3 D_0020B4E0;
extern ParticleDefinition D_001F2140;
extern ParticleDefinition D_0037DFB8;
extern int func_023920(int, int);
extern void func_177950(Gadget *, Settings *);
extern int func_067780(Game *);
extern void func_11EF40(Vec3 *, Matrix4 *, Vec3 *);
extern Matrix4 *func_067A70(Game *);
extern void func_11D030(Vec3 *, Matrix4 *);
extern void func_121C08(Vec3 *, void *, const Matrix4 *, float, float, float);
extern void func_1205A0(Vec3 *, Vec3 *, Vec3 *);
extern void func_121928(Vec3 *, Vec3 *, Matrix4 *);
extern void func_11CFD0(Vec3 *, Matrix4 *);
extern void func_0EB9A8(unsigned int, Vec3 *, Vec3 *, float);
extern void func_1729C0(Gadget *, void *, Settings *, int, int);
extern void func_174300(Gadget *, void *, Settings *, Matrix4 *, int, int, int,
                        float, float);
extern void func_178268(Vec3 *, unsigned int, float, float, float);
extern void func_097768(int, int, int, int, unsigned int, unsigned int,
                        unsigned int);
extern void func_11ECD0(Vec3 *, Vec3 *, Vec3 *);
extern void func_1D2E98(void *, ParticleDefinition *, void *, float);
extern int func_1D3038(int);
extern void func_100F30(void *, void *, void *, int, Vec3 *, Vec3 *, Vec3 *,
                        Vec3 *, float);
extern void func_1D3058(ParticleDefinition *, int);
extern void func_1757F8(Record *, Settings *);

static inline void copy_vector(Vec3 *dest, const Vec3 *src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

static inline void negate_vector(Vec3 *dest, const Vec3 *src)
{
    dest->x = -src->x;
    dest->y = -src->y;
    dest->z = -src->z;
}

static inline void add_vector(Vec3 *dest, const Vec3 *src)
{
    dest->x += src->x;
    dest->y += src->y;
    dest->z += src->z;
}

void func_178378(Gadget *gadget)
{
    Record *record;
    Game *game;
    GadgetStats *stats;
    Settings *settings;
    int independent_camera;
    int effect_enabled;
    float phase;
    Vec3 basis[3];

    record = gadget->record;
    game = record->game;
    stats = (GadgetStats *)func_023920(11, game->player);
    settings = &D_0037D678[stats->level > 2 ? 3 : stats->level];
    func_177950(gadget, settings);
    independent_camera = func_067780(game);
    func_11EF40(&record->basis[3], &gadget->transform, &D_0020B428);

    if (independent_camera) {
        Matrix4 *camera = func_067A70(game);
        func_11D030(record->basis, camera);
        func_121C08(record->basis, 0, camera,
                    D_0020B438.x, D_0020B438.y, D_0020B438.z);
    } else if (record->orient) {
        func_1205A0(&basis[0], &basis[1], &record->normal);
        copy_vector(&basis[2], &record->normal);
        func_121928(record->basis, basis, game->camera);
    } else {
        func_11CFD0(record->basis, game->camera);
    }
    if (record->emit)
        func_0EB9A8(18, &record->basis[3], &record->basis[2], 0.5f);

    effect_enabled = stats->effect_enabled != 0;
    switch (gadget->mode) {
    case 0:
        phase = 0.0f;
        break;
    case 2: {
        float distance = record->distance + 2.0f;
        if (distance < settings->distance_limit)
            distance = settings->distance_limit;
        record->distance = distance;
        phase = 1.0f;
        func_1729C0(gadget, (char *)record + 0x44, settings,
                    effect_enabled, stats->alternate_effect != 0);
        break;
    }
    case 1:
    case 3:
        phase = record->progress;
        break;
    default:
        /* The remaining path reaches the call without setting its first
         * float argument. Only modes 0 through 3 are modelled here. */
        return;
    }
    func_174300(gadget, (char *)record + 0x44, settings, game->camera, 0,
                effect_enabled, independent_camera, phase, record->progress);

    phase = record->progress;
    if (phase != 0.0f) {
        unsigned int color;
        if (settings->first_color)
            func_178268(&record->basis[3], settings->first_color,
                        settings->first_lo, settings->first_hi, phase);
        if (settings->second_color) {
            Vec3 position;
            float distance = record->distance - 1.0f;
            position.x = record->basis[3].x + distance * record->basis[2].x;
            position.y = record->basis[3].y + distance * record->basis[2].y;
            position.z = record->basis[3].z + distance * record->basis[2].z;
            func_178268(&position, settings->second_color,
                        settings->second_lo, settings->second_hi, phase);
        }
        color = settings->blend_color;
        if (color) {
            float white = (1.0f - phase) * 255.0f;
            unsigned int red = (int)(white + (255.0f - (float)(color & 0xFF)) * phase);
            unsigned int green = (int)(white + (255.0f - (float)((color >> 8) & 0xFF)) * phase);
            unsigned int blue = (int)(white + (255.0f - (float)((color >> 16) & 0xFF)) * phase);
            func_097768(0, 0, 0x200, 0x1A0, 0xFFFFFF,
                        0xFF000000 | blue << 16 | green << 8 | red, 0xB7FC0148);
        }
    }

    if (stats->sparks && record->timer < 0.0f) {
        ParticleDefinition *definition;
        int output;

        phase = settings->emission_scale * record->scale * phase;
        negate_vector(&record->axes[0], &gadget->transform.row[2].xyz);
        copy_vector(&record->axes[1], &gadget->transform.row[0].xyz);
        negate_vector(&record->axes[2], &gadget->transform.row[1].xyz);
        func_11ECD0(&record->origin, record->axes, &D_0020B4E0);
        add_vector(&record->origin, &gadget->transform.row[3].xyz);
        copy_vector(&record->old_origin, &record->origin);
        copy_vector(&record->old_axis, &record->axes[2]);
        copy_vector(&record->new_origin, &record->origin);
        copy_vector(&record->new_axis, &record->axes[2]);
        func_1D2E98(record->emission_state, &D_001F2140, record->emissions, phase);
        definition = independent_camera ? &D_0037DFB8 : &D_001F2140;
        output = func_1D3038(1);
        if (output) {
            func_100F30((void *)output, record->emission_state,
                        definition->particle_data, 2, &record->axes[0],
                        &record->axes[1], &record->axes[2], &record->new_origin,
                        definition->scale + definition->step * phase);
            func_1D3058(definition, 1);
        }
    }
    func_1757F8(record, settings);
}

/*
 * USA REL trial under GNU EE divpad. Links 1652 of 1684 bytes in level 09.
 * The first differing word is +0x14 in the saved register selection.
 * Reopen after reviewing the dispatcher-visible mode domain and reconciling
 * the particle buffer acquisition and submission contracts.
 */
