/*
 * USA LEVEL_08:0x0A51F0, 1824-byte callback span. Projects a packed particle
 * and queues a two-vertex primitive. The first vertex's q field is untouched.
 *
 * The pinned -O2 -G0 trial first differs at +0x00, in the stack frame.
 * Revisit with an established live range for the projected coordinates across
 * the draw registration call and reviewed bindings for the placement data.
 */
typedef struct {
    float transform[4][4];
    unsigned char unknown_40[0x80];
    float offset_x;
    float offset_y;
    float offset_z;
    float clip_x;
    float clip_y;
    float width_scale;
    float height_scale;
    unsigned char unknown_DC[4];
    unsigned int pool_index;
} ParticleDrawContext;

typedef struct {
    float x;
    float y;
    float z;
    unsigned int flags;
    float width;
    float height;
    unsigned int color;
    int depth_bias;
    unsigned int texcoord0;
    unsigned int texcoord1;
} PackedParticle;

typedef struct {
    float u;
    float v;
    float q;
    unsigned int unknown_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} ParticleVertex;

extern int D_0025A5F8[];
extern unsigned int D_0025A620[];
extern unsigned int D_002EB888[];
extern int D_002EB890[];
extern int D_002EB8A8[];
extern int D_002EB8B0[];
extern int D_002EB8B8[];

extern int func_0A0A10(unsigned int address, int count, unsigned int flags,
                       int kind, int sort_key, const void *extra, unsigned int index);

void func_0A51F0(const ParticleDrawContext *context, const PackedParticle *record)
{
    const float (*matrix)[4] = context->transform;
    float x = record->x * matrix[0][0] + record->y * matrix[1][0]
              + record->z * matrix[2][0] + matrix[3][0];
    float y = record->x * matrix[0][1] + record->y * matrix[1][1]
              + record->z * matrix[2][1] + matrix[3][1];
    float z = record->x * matrix[0][2] + record->y * matrix[1][2]
              + record->z * matrix[2][2] + matrix[3][2];
    float w = record->x * matrix[0][3] + record->y * matrix[1][3]
              + record->z * matrix[2][3] + matrix[3][3];
    float width = record->width;
    float height = record->height;
    float reciprocal;
    float half_width;
    float half_height;
    int x0, y0, x1, y1, depth;
    unsigned int flags, index, alignment_mask, address;
    int available, bytes;
    unsigned int color, texcoord0, texcoord1;
    int biased_depth;
    float vertex_depth;
    ParticleVertex *vertex;

    if (w < (height < width ? width : height))
        return;

    reciprocal = 1.0f / w;
    x *= reciprocal;
    y *= reciprocal;
    half_width = context->width_scale * (width * reciprocal);
    half_height = context->height_scale * (height * reciprocal);
    z = context->offset_z + z * reciprocal;
    x0 = (int)((context->offset_x + x) - half_width);
    y0 = (int)((context->offset_y + y) - half_height);
    x1 = (int)((context->offset_x + x) + half_width);
    y1 = (int)((context->offset_y + y) + half_height);
    depth = (int)z;

    if (context->clip_x < __builtin_fabsf(x) - half_width ||
        context->clip_y < __builtin_fabsf(y) - half_height)
        return;

    flags = record->flags;
    index = context->pool_index;
    alignment_mask = D_0025A620[(flags & 0x3Cu) >> 2] - 1;
    address = (D_002EB888[index] + alignment_mask) & ~alignment_mask;
    available = D_002EB890[index] - (int)(address - D_002EB888[index]);
    bytes = 2 * D_0025A5F8[(flags & 0x3Cu) >> 2];
    if (available < bytes)
        return;

    D_002EB8B8[index] = -1;
    D_002EB890[index] = available - bytes;
    D_002EB888[index] = address + bytes;
    D_002EB8A8[index] = 0;
    D_002EB8B0[index] = 0;

    if (func_0A0A10(address, 2, flags, 0, 0, 0, index) == 0 || address == 0)
        return;

    color = record->color;
    biased_depth = (int)((unsigned int)depth + (unsigned int)record->depth_bias);
    if (biased_depth >= 0xFFFFFF)
        biased_depth = 0xFFFFFF;
    if (biased_depth < 0)
        biased_depth = 0;

    texcoord0 = record->texcoord0;
    texcoord1 = record->texcoord1;
    vertex_depth = (float)biased_depth;
    vertex = (ParticleVertex *)address;
    vertex[0].u = (float)(texcoord0 & 0xFFFFu);
    vertex[0].v = (float)(texcoord0 >> 16);
    vertex[0].x = (float)x0;
    vertex[0].y = (float)y0;
    vertex[0].z = vertex_depth;
    vertex[0].w = 1.0f;
    vertex[0].r = (float)(color & 0xFFu) * 0.5f;
    vertex[0].g = (float)((color >> 8) & 0xFFu) * 0.5f;
    vertex[0].b = (float)((color >> 16) & 0xFFu) * 0.5f;
    vertex[0].a = (float)(color >> 24) * 0.5f;

    vertex[1].u = (float)(texcoord1 & 0xFFFFu);
    vertex[1].v = (float)(texcoord1 >> 16);
    vertex[1].q = 1.0f;
    vertex[1].r = (float)(color & 0xFFu) * 0.5f;
    vertex[1].g = (float)((color >> 8) & 0xFFu) * 0.5f;
    vertex[1].b = (float)((color >> 16) & 0xFFu) * 0.5f;
    vertex[1].a = (float)(color >> 24) * 0.5f;
    vertex[1].x = (float)x1;
    vertex[1].y = (float)y1;
    vertex[1].z = vertex_depth;
    vertex[1].w = 1.0f;
}
