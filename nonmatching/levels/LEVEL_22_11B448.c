/* Submits two draw passes after clamping the intensity and selecting the
   material parameters from the object's mode. */
typedef struct {
    float u, v;
} TexCoord;

typedef struct {
    int flags;
    const void *matrix;
    TexCoord first;
    TexCoord second;
    unsigned int color;
} DrawMaterial;

typedef struct {
    char pad00[0x30];
    char matrix[0x30];
    float distance;
    char pad64[4];
    int slot;
} DrawState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    DrawState *state;
} DrawObject;

typedef struct {
    void *mesh;
    int kind;
    unsigned int id;
} MeshSlot;

typedef struct {
    char pad00[0x80];
    MeshSlot slots[6];
    unsigned int first_id;
    unsigned int second_id;
    int kind;
} MeshResources;

extern MeshResources D_002E7C08;
extern TexCoord D_002E7CF0, D_002E7CF8, D_002E7D00, D_002E7D08;
extern const TexCoord D_00179068, D_00179070;
extern unsigned int D_001557F4;
extern unsigned int D_001F21E8[], D_001F21F0[];
extern int D_001F21F8[];
extern unsigned int func_14A630(float);
extern void *func_089630(void *, int, unsigned int, int, int, const DrawMaterial *,
                         unsigned int);

void func_11B448(DrawObject *object)
{
    DrawState *state;
    DrawMaterial material;
    float intensity, alpha;
    float low = 0.0f, high = 1.0f;
    const float *clamped;
    const TexCoord *first;
    const TexCoord *second;
    unsigned int first_color, second_color;
    unsigned int view;
    void *mesh;
    int kind;
    unsigned int id;

    if (object == 0 || (state = object->state) == 0)
        return;

    intensity = (256.0f - state->distance) * 0.0078125f;
    if (intensity < low)
        clamped = &low;
    else if (intensity > high)
        clamped = &high;
    else
        clamped = &intensity;
    alpha = *clamped * 96.0f;
    first_color = (func_14A630(alpha) << 24) | 0x00404030u;
    second_color = (func_14A630(alpha) << 24) | 0x00808000u;

    first = object->mode == 1 ? &D_002E7CF8 : &D_002E7CF0;
    second = object->mode == 1 ? &D_002E7D08 : &D_002E7D00;

    material.flags = 15;
    material.matrix = state;
    material.first = *first;
    material.second = D_00179068;
    material.color = first_color;
    kind = D_002E7C08.kind;
    id = D_002E7C08.first_id;
    mesh = D_002E7C08.slots[state->slot].mesh;
    for (view = 0; view < 1; view++) {
        if (D_001557F4 & (1u << view)) {
            D_001F21E8[view] = 0;
            D_001F21F0[view] = 0;
            D_001F21F8[view] = -1;
            func_089630(mesh, kind, id, 0, 0, &material, view);
        }
    }

    material.flags = 15;
    material.matrix = state->matrix;
    material.first = *second;
    material.second = D_00179070;
    material.color = second_color;
    kind = D_002E7C08.kind;
    id = D_002E7C08.second_id;
    mesh = D_002E7C08.slots[state->slot].mesh;
    for (view = 0; view < 1; view++) {
        if (D_001557F4 & (1u << view)) {
            D_001F21E8[view] = 0;
            D_001F21F0[view] = 0;
            D_001F21F8[view] = -1;
            func_089630(mesh, kind, id, 0, 0, &material, view);
        }
    }
}

/* USA LEVEL_22 links 784 of 804 bytes with pinned.
   195 differing words, first at +0x4.
   Compare the recovered aggregate and clamp layout against adjacent draw
   controls and qualify local material data bindings. */
