/*
 * USA LEVEL_01.REL:0x181910, pinned -O2 -G0.
 * 304/360 linked bytes, 87 differing words,
 * first difference at +0x0.
 * Reopen when evidence can trace the material-mode caller and recover the
 * render record cursor.
 */

typedef struct {
    int rings;
    int segments;
    float radius, height, scale;
} GeometryConfig;

typedef struct {
    void *vertices;
    int count;
    unsigned int state;
} Geometry;

typedef struct {
    char pad00[0x30];
    unsigned int index;
    unsigned int mode;
} Material;

typedef struct {
    float scale;
    char pad04[4];
    unsigned int word;
    float inverse;
    unsigned int mask;
    float opacity;
} RenderState;

typedef struct {
    char pad00[0x228];
    Material *materials;
    unsigned int count;
    RenderState state;
    char pad248[8];
} Model;

typedef struct {
    unsigned int mode[0x2CC / 4];
} MaterialModes;

extern const GeometryConfig D_00207BD8[2];
extern Geometry D_00396B4C[2];
extern Model D_00395FE0[4];
extern const MaterialModes D_00297DC0;
extern void func_09E8F8(void *vertices, int count, int rings, int segments,
                        int mode, float radius, float height, float scale);
extern void func_1E5E98(RenderState *state);

void func_181910(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        const GeometryConfig *config = &D_00207BD8[i];
        Geometry *geometry = &D_00396B4C[i];
        int count = (2 * (config->segments + 1) + 1) * (config->rings - 1) - 1;

        geometry->count = count;
        func_09E8F8(geometry->vertices, count, config->rings,
                    config->segments, 0, config->radius, config->height, config->scale);
    }

    for (i = 0; i < 4; i++) {
        Model *model = &D_00395FE0[i];
        unsigned int count = model->count;
        unsigned int j;

        for (j = 0; j < count; j++) {
            Material *material = &model->materials[j];

            material->mode = (material->mode & 0xF800FFFFU) |
                             (D_00297DC0.mode[material->index] << 16);
        }
        func_1E5E98(&model->state);
    }
}
