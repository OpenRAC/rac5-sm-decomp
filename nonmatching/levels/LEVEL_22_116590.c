/* Advances the two texture phases and submits the linked object's mesh in
   two draw passes. */
typedef struct {
    float u, v;
} TexCoord;

typedef struct {
    int flags;
    const void *matrix;
    TexCoord first, second;
    unsigned int color;
} DrawMaterial;

typedef struct DrawObject DrawObject;

typedef struct {
    char pad00[0x40];
    char matrix[0x30];
    DrawObject *linked;
    char pad74[0x18];
    float size;
    char pad90[8];
    float phase_first;
    float phase_second;
    float distance;
} DrawState;

typedef struct {
    char pad00[8];
    float scale;
} DrawConfig;

struct DrawObject {
    char pad00[0x54];
    DrawConfig *config;
    DrawState *state;
};

typedef struct {
    char pad00[0x100];
    unsigned int id;
    void *default_mesh;
    void *resized_mesh;
    int kind;
    char pad110[4];
    float size;
} DrawResources;

typedef struct {
    char pad00[0x1D0];
    unsigned int first;
    char pad1D4[0x8C];
    unsigned int second;
} DrawIds;

extern DrawResources D_002E7880;
extern DrawIds D_001ED980;
extern const TexCoord D_00178CE8, D_00178CF0;
extern unsigned int D_001557F4;
extern unsigned int D_001F21E8[], D_001F21F0[];
extern int D_001F21F8[];
extern void func_08D018(void *, int, int, unsigned int, unsigned int, float);
extern void *func_089630(void *, int, unsigned int, int, int, const DrawMaterial *,
                         unsigned int);
extern float fmodf(float, float);
extern void *clear_bytes(void *, int, unsigned int) __asm__("memset");

void func_116590(DrawObject *object)
{
    DrawResources *resources = &D_002E7880;
    DrawConfig *config;
    DrawState *state, *linked;
    void *mesh;
    unsigned int color;
    TexCoord phase;
    DrawMaterial first, second;
    unsigned int view;

    if (object == 0)
        return;
    config = object->config;
    state = object->state;
    if (config == 0 || state == 0 || state->linked == 0)
        return;
    linked = state->linked->state;
    if (linked == 0)
        return;

    mesh = resources->default_mesh;
    if (config->scale != 1.0f) {
        float size = (linked->size * 4.0f) / (state->size * 10.0f);

        mesh = resources->resized_mesh;
        if (size != resources->size) {
            resources->size = size;
            func_08D018(mesh, resources->kind, 8, 0xFFFFFFFFu, 0x80C4C4C4u, size);
        }
    }

    state->phase_first += 1.0f;
    state->phase_first = fmodf(state->phase_first, -15.0f);
    clear_bytes(&phase, 0, sizeof(phase));
    phase.v = state->phase_first / -15.0f;
    color = 0x80FFFFFFu;
    if (state->distance > 128.0f)
        color = ((unsigned int)(int)((196.0f - state->distance) * 255.0f / 68.0f)
                 << 24) | 0x00FFFFFFu;

    first.flags = 15;
    first.matrix = state->matrix;
    first.first = phase;
    first.second = D_00178CE8;
    first.color = color;
    resources->id = (D_001ED980.first << 16) | 0x50002451u;
    for (view = 0; view < 1; view++) {
        if (D_001557F4 & (1u << view)) {
            D_001F21E8[view] = 0;
            D_001F21F0[view] = 0;
            D_001F21F8[view] = -1;
            func_089630(mesh, resources->kind, resources->id, 0, 0, &first, view);
        }
    }

    state->phase_second += 1.0f;
    state->phase_second = fmodf(state->phase_second, -30.0f);
    phase.v = state->phase_second / -30.0f;
    second.flags = 15;
    second.matrix = first.matrix;
    second.first = phase;
    second.second = D_00178CF0;
    second.color = 0xCC8000DDu;
    resources->id = (D_001ED980.second << 16) | 0x50002451u;
    for (view = 0; view < 1; view++) {
        if (D_001557F4 & (1u << view)) {
            D_001F21E8[view] = 0;
            D_001F21F0[view] = 0;
            D_001F21F8[view] = -1;
            func_089630(mesh, resources->kind, resources->id, 0, 0, &second, view);
        }
    }
}

/* USA LEVEL_22 links 956 of 1000 bytes with gnu-ee-trial-divpad.
   242 differing words, first at +0x4.
   Verify the resource and draw contracts from adjacent accepted calls and
   recover the first-phase/material lifetime. */
