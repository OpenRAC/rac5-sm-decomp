/* RAC5 role
 * Symbol: func_116590
 * Name: DrawRaceRing
 * Kind: descriptive
 * Subsystem: Skyboard race / Rings
 * Confidence: medium
 * Behavior: Draws the two passes of an air race ring; it returns at once
 *   when the ring has no state or no attached object. A scaled ring uses its
 *   own mesh, which is rebuilt when the ratio between the attached object and
 *   the ring changes. Both passes scroll their texture, and the first one
 *   fades out beyond 128 units.
 * Evidence: func_08D018 builds the ring mesh with eight segments and
 *   func_089630 draws a mesh with a texture word made from D_001ED980 and a
 *   material. The ring update at LEVEL_22:0x115E60 calls this body.
 *   func_089630 has no accepted source.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x116590; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x116590 */
typedef struct {
    float u;
    float v;
} TexCoord;

typedef struct {
    int flags;
    const void *matrix;
    TexCoord offset;
    TexCoord scale;
    unsigned int color;
} Material;

typedef struct Object Object;

typedef struct {
    char pad_00[0x40];
    char matrix_40[0x30];
    Object *linked_70;
    char pad_74[0x18];
    float size_8C;
    char pad_90[8];
    float first_98;
    float second_9C;
    float distance_A0;
} State;

typedef struct {
    char pad_00[8];
    float scale_08;
} Settings;

struct Object {
    char pad_00[0x54];
    Settings *settings_54;
    State *state_58;
};

typedef struct {
    char pad_00[0x100];
    unsigned int texture_100;
    void *plain_104;
    void *stretched_108;
    unsigned int count_10C;
    char pad_110[4];
    float size_114;
} Resources;

typedef struct {
    unsigned int id;
    int pad_04[3];
} Texture;

extern Resources D_002E7880;
extern Texture D_001ED980[];
extern TexCoord D_00178CE8;
extern TexCoord D_00178CF0;
extern unsigned int D_001557F4;
extern int D_001F21E8[];
extern int D_001F21F0[];
extern int D_001F21F8[];
extern float fmodf(float value, float divisor);
extern void *memset(void *out, int value, unsigned int size);
extern void func_08D018(void *mesh, unsigned int count, int segments, unsigned int outer, unsigned int inner, float radius);
extern int func_089630(void *mesh, unsigned int count, unsigned int texture, int a, int b, const Material *material, unsigned int view);

static inline void DrawMesh(void *mesh, unsigned int count, unsigned int texture, const Material *material)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001557F4 & (1 << view)) {
            D_001F21E8[view] = 0;
            D_001F21F0[view] = 0;
            D_001F21F8[view] = -1;
            func_089630(mesh, count, texture, 0, 0, material, view);
        }
    }
}

static inline void DrawPass(void *mesh, unsigned int count, unsigned int texture, const void *matrix, const TexCoord *offset,
                            const TexCoord *scale, unsigned int color)
{
    Material material;

    material.flags = 15;
    material.matrix = matrix;
    material.offset = *offset;
    material.scale = *scale;
    material.color = color;
    DrawMesh(mesh, count, texture, &material);
}

static inline void Clear(void *out, unsigned int size)
{
    memset(out, 0, size);
}

static inline void SetOffset(TexCoord *out, const float *value)
{
    TexCoord offset;
    TexCoord *local = &offset;

    Clear(local, sizeof(offset));
    offset.v = *value / -15.0f;
    *out = *local;
}

void func_116590(Object *object)
{
    Settings *settings;
    State *state;
    State *linked;
    void *mesh;
    TexCoord offset;
    unsigned int color;

    if (object == 0)
        return;
    settings = object->settings_54;
    state = object->state_58;
    if (settings == 0 || state == 0 || state->linked_70 == 0)
        return;
    linked = state->linked_70->state_58;
    if (linked == 0)
        return;
    mesh = D_002E7880.plain_104;
    if (settings->scale_08 != 1.0f) {
        float size = linked->size_8C * 4.0f / (state->size_8C * 10.0f);

        mesh = D_002E7880.stretched_108;
        if (size != D_002E7880.size_114) {
            D_002E7880.size_114 = size;
            func_08D018(mesh, D_002E7880.count_10C, 8, 0xFFFFFFFF, 0x80C4C4C4, size);
        }
    }
    state->first_98 += 1.0f;
    state->first_98 = fmodf(state->first_98, -15.0f);
    SetOffset(&offset, &state->first_98);
    color = 0x80FFFFFF;
    if (state->distance_A0 > 128.0f)
        color = ((int)((196.0f - state->distance_A0) * 255.0f / 68.0f) << 24) | 0xFFFFFF;
    D_002E7880.texture_100 = (D_001ED980[29].id << 16) | 0x50002451;
    DrawPass(mesh, D_002E7880.count_10C, D_002E7880.texture_100, state->matrix_40, &offset, &D_00178CE8, color);
    state->second_9C += 1.0f;
    state->second_9C = fmodf(state->second_9C, -30.0f);
    offset.v = state->second_9C / -30.0f;
    D_002E7880.texture_100 = (D_001ED980[38].id << 16) | 0x50002451;
    color = 0xCC8000DD;
    DrawPass(mesh, D_002E7880.count_10C, D_002E7880.texture_100, state->matrix_40, &offset, &D_00178CF0, color);
}
