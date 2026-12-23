/* RAC5 role
 * Symbol: func_1447A0
 * Name: DrawBoostConePasses
 * Kind: descriptive
 * Subsystem: Skyboard race / Track objects
 * Confidence: medium
 * Behavior: Draws the two passes of a cone shaped push zone. The opacity of
 *   both passes falls from 128 to 256 units of distance, and the scale of the
 *   texture depends on whether the object is in mode 1. It returns at once
 *   without an object or state.
 * Evidence: Each pass resets the draw state of the visible view and calls
 *   func_08E2F8 with the mesh, a texture word and a material. The update of
 *   the push zone at LEVEL_22:0x11BC08 calls this body. func_08E2F8 has no
 *   accepted source.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1447A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1447A0 */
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

extern Resources D_00363960;
extern TexCoord D_00363A48;
extern TexCoord D_00363A50;
extern TexCoord D_00363A58;
extern TexCoord D_00363A60;
extern TexCoord D_001F0070;
extern TexCoord D_001F0078;
extern unsigned int D_001C9874;
extern int D_0026DA68[];
extern int D_0026DA70[];
extern int D_0026DA78[];
extern unsigned int func_1BE6B8(float value);
extern int func_08E2F8(void *mesh, unsigned int count, unsigned int texture, int a, int b, const Material *material, unsigned int view);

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
        if (D_001C9874 & (1 << view)) {
            D_0026DA68[view] = 0;
            D_0026DA70[view] = 0;
            D_0026DA78[view] = -1;
            func_08E2F8(mesh, count, texture, 0, 0, material, view);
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

void func_1447A0(Object *object)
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
    first = (func_1BE6B8(alpha) << 24) | 0x404030;
    second = (func_1BE6B8(alpha) << 24) | 0x808000;
    first_scale = object->mode_45 == 1 ? &D_00363A50 : &D_00363A48;
    second_scale = object->mode_45 == 1 ? &D_00363A60 : &D_00363A58;
    DrawPass(D_00363960.slots_80[state->slot_68].mesh, D_00363960.count_D0, D_00363960.first_C8, state->matrix_00, first_scale, &D_001F0070, first);
    DrawPass(D_00363960.slots_80[state->slot_68].mesh, D_00363960.count_D0, D_00363960.second_CC, state->matrix_30, second_scale, &D_001F0078, second);
}
