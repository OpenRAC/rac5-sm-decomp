/* RAC5 role
 * Symbol: func_11B448
 * Name: DrawBoostConePasses
 * Kind: descriptive
 * Subsystem: Skyboard race / Track objects
 * Confidence: medium
 * Behavior: Draws the two passes of a cone shaped push zone. The opacity of
 *   both passes falls from 128 to 256 units of distance, and the scale of the
 *   texture depends on whether the object is in mode 1. It returns at once
 *   without an object or state.
 * Evidence: Each pass resets the draw state of the visible view and calls
 *   func_089630 with the mesh, a texture word and a material. The update of
 *   the push zone at LEVEL_22:0x11BC08 calls this body. func_089630 has no
 *   accepted source.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x11B448; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x11B448 */
typedef struct {
    float u;
    float v;
} TexCoord;

typedef struct {
    int flags;
    const void *matrix;
    TexCoord scale;
    TexCoord offset;
    unsigned int color;
} Material;

typedef struct {
    char matrix_00[0x30];
    char matrix_30[0x30];
    float distance_60;
    char pad_64[4];
    int slot_68;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
    char pad_46[0x12];
    State *state_58;
} Object;

typedef struct {
    void *mesh;
    int field_04;
    int field_08;
} MeshSlot;

typedef struct {
    char pad_00[0x80];
    MeshSlot slots_80[6];
    unsigned int first_C8;
    unsigned int second_CC;
    unsigned int count_D0;
} Resources;

extern Resources D_002E7C08;
extern TexCoord D_002E7CF0;
extern TexCoord D_002E7CF8;
extern TexCoord D_002E7D00;
extern TexCoord D_002E7D08;
extern TexCoord D_00179068;
extern TexCoord D_00179070;
extern unsigned int D_001557F4;
extern int D_001F21E8[];
extern int D_001F21F0[];
extern int D_001F21F8[];
extern unsigned int func_14A630(float value);
extern int func_089630(void *mesh, unsigned int count, unsigned int texture, int a, int b, const Material *material, unsigned int view);

static inline const float *ClampReference(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static inline float Clamp(float value, float low, float high)
{
    value = *ClampReference(&value, &low, &high);
    return value;
}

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

static inline void DrawPass(void *mesh, unsigned int count, unsigned int texture, const void *matrix, const TexCoord *scale, const TexCoord *offset, unsigned int color)
{
    Material material;

    material.flags = 15;
    material.matrix = matrix;
    material.scale = *scale;
    material.offset = *offset;
    material.color = color;
    DrawMesh(mesh, count, texture, &material);
}

void func_11B448(Object *object)
{
    State *state;
    float fade;
    float alpha;
    unsigned int first;
    unsigned int second;
    const TexCoord *first_scale;
    const TexCoord *second_scale;

    if (object == 0)
        return;
    state = object->state_58;
    if (state == 0)
        return;
    fade = Clamp((256.0f - state->distance_60) * 0.0078125f, 0.0f, 1.0f);
    alpha = fade * 96.0f;
    first = (func_14A630(alpha) << 24) | 0x404030;
    second = (func_14A630(alpha) << 24) | 0x808000;
    first_scale = object->mode_45 == 1 ? &D_002E7CF8 : &D_002E7CF0;
    second_scale = object->mode_45 == 1 ? &D_002E7D08 : &D_002E7D00;
    DrawPass(D_002E7C08.slots_80[state->slot_68].mesh, D_002E7C08.count_D0, D_002E7C08.first_C8, state->matrix_00, first_scale, &D_00179068, first);
    DrawPass(D_002E7C08.slots_80[state->slot_68].mesh, D_002E7C08.count_D0, D_002E7C08.second_CC, state->matrix_30, second_scale, &D_00179070, second);
}
