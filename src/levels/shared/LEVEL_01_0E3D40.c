/* RAC5 role
 * Symbol: func_0E3D40
 * Name: WriteRotatedSprites
 * Kind: descriptive
 * Subsystem: Graphics / Particle geometry
 * Confidence: high
 * Behavior: Projects the particles of every list with the camera matrix and
 *   writes a rotated quad of six strip vertices for each visible one. Hidden
 *   particles, particles that are masked out for the current view, particles
 *   behind the near limit and particles outside the clip limits are skipped.
 *   The depth is shifted by the bias of the particle and clamped to 24 bits,
 *   the first and last vertex repeat a corner with a zero color to join the
 *   strips, and the number of written vertices is returned. A list that does
 *   not fit in the buffer is shortened.
 * Evidence: The function has the same arguments, list ring and camera record
 *   as the two vertex sprite writer LEVEL_01:0x0E50D8. The four corners come
 *   from the cosine and sine at 0x28 and 0x2C of the particle multiplied by
 *   the projected half size, and the texture corners come from the width and
 *   height of the draw target. The byte at 0x1B hides a particle and the mask
 *   at 0x44 is tested with the view index at 0xE0 of the camera record.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E3D40, LEVEL_02.REL + 0x0EA6D0,
 *   LEVEL_03.REL + 0x0E3B28 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0E3D40 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    short depth;
    char pad1A;
    unsigned char hidden;
    float age;
    unsigned int color;
    float size;
    float cosine;
    float sine;
    char pad30[0x14];
    unsigned int views;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleList;

typedef struct {
    float s, t, q;
    float pad0C;
    float color[4];
    Vec3 position;
    float w;
} Vertex;

typedef struct {
    float matrix[4][4];
    char pad40[0x80];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
    char padDC[4];
    int view;
} Context;

typedef struct {
    Context *context;
    unsigned short width;
    unsigned short height;
} DrawTarget;

extern float fabsf(float value);

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ void SetTexture(Vertex *vertex, unsigned int packed)
{
    vertex->s = (float)(packed & 0xFFFF);
    vertex->t = (float)(packed >> 16 & 0xFFFF);
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->color[0] = (float)(color & 0xFF) * 0.5f;
    vertex->color[1] = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->color[2] = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->color[3] = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void ClearTexture(Vertex *vertex)
{
    vertex->s = 0.0f;
    vertex->t = 0.0f;
}

static __inline__ void ClearColor(Vertex *vertex)
{
    vertex->color[0] = 0.0f;
    vertex->color[1] = 0.0f;
    vertex->color[2] = 0.0f;
    vertex->color[3] = 0.0f;
}

static __inline__ void SetPosition(Vertex *vertex, int x, int y, int z)
{
    vertex->position.x = (float)x;
    vertex->position.y = (float)y;
    vertex->position.z = (float)z;
    vertex->w = 1.0f;
}

#define WRITE_VERTEX(dst, address, set_texture, set_color, px, py, pz) \
    do { \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it 63 of 724 words differ */ \
            dst = (address); \
            set_texture; \
            dst->q = 1.0f; \
            set_color; \
            SetPosition(dst, px, py, pz); \
        } while (0); \
    } while (0)

int func_0E3D40(Vertex *vertices, int capacity, ParticleList *head, DrawTarget *target)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    Context *context = target->context;
    float center_x = context->center_x;
    float center_y = context->center_y;
    float center_z = context->center_z;
    float limit_x = context->limit_x;
    float limit_y = context->limit_y;
    float scale_x = context->scale_x;
    float scale_y = context->scale_y;
    float m00 = context->matrix[0][0];
    float m01 = context->matrix[0][1];
    float m02 = context->matrix[0][2];
    float m03 = context->matrix[0][3];
    float m10 = context->matrix[1][0];
    float m11 = context->matrix[1][1];
    float m12 = context->matrix[1][2];
    float m13 = context->matrix[1][3];
    float m20 = context->matrix[2][0];
    float m21 = context->matrix[2][1];
    float m22 = context->matrix[2][2];
    float m23 = context->matrix[2][3];
    float m30 = context->matrix[3][0];
    float m31 = context->matrix[3][1];
    float m32 = context->matrix[3][2];
    float m33 = context->matrix[3][3];
    unsigned int right = target->width;
    unsigned int bottom = target->height << 16;
    unsigned int corner = right | bottom;
    ParticleList *list;
    ParticleList *next;

    for (list = head->next, next = list->next; list != head; list = next, next = list->next) {
        Particle *particle;
        Particle *end;
        int room = limit - vertex;

        if (room < list->count * 6) {
            list->count = room / 6;
            if (list->count == 0)
                continue;
        }
        particle = list->particles + list->first;
        end = particle + list->count;
        do {
            if (!particle->hidden && (particle->views & (1 << target->context->view))) {
                unsigned int color = particle->color;
                float px = particle->position.x;
                float py = particle->position.y;
                float pz = particle->position.z;
                float size = particle->size;
                int x0, y0, x1, y1, x2, y2, x3, y3;
                int depth;
                Vertex *edge;
                Vertex *first;
                Vertex *out;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                    float x = px * m00 + py * m10 + pz * m20 + m30;
                    float y = px * m01 + py * m11 + pz * m21 + m31;
                    float z = px * m02 + py * m12 + pz * m22 + m32;
                    float w = px * m03 + py * m13 + pz * m23 + m33;
                    float inverse, radius;
                    float half_x, half_y;
                    float screen_x, screen_y, screen_z;
                    float mid_x, mid_y, mid_z;
                    float cos_x, sin_x, cos_y, sin_y;
                    float edge_x, edge_y;

                    if (w < size)
                        goto skip;
                    inverse = 1.0f / w;
                    radius = size * inverse;
                    screen_x = x * inverse;
                    screen_y = y * inverse;
                    screen_z = z * inverse;
                    half_x = scale_x * radius;
                    half_y = scale_y * radius;
                    sin_x = particle->sine * half_x;
                    cos_x = particle->cosine * half_x;
                    cos_y = particle->cosine * half_y;
                    sin_y = particle->sine * half_y;
                    mid_x = center_x + screen_x;
                    mid_y = center_y + screen_y;
                    mid_z = center_z + screen_z;
                    edge_x = fabsf(screen_x) - fabsf(sin_x) - fabsf(cos_x);
                    edge_y = fabsf(screen_y) - fabsf(cos_y) - fabsf(sin_y);
                    x0 = (int)(mid_x - sin_x - cos_x);
                    y0 = (int)(mid_y - cos_y + sin_y);
                    x1 = (int)(mid_x - sin_x + cos_x);
                    y1 = (int)(mid_y - cos_y - sin_y);
                    x2 = (int)(mid_x + sin_x - cos_x);
                    y2 = (int)(mid_y + cos_y + sin_y);
                    x3 = (int)(mid_x + sin_x + cos_x);
                    y3 = (int)(mid_y + cos_y - sin_y);
                    depth = (int)mid_z;
                    if (limit_x < edge_x || limit_y < edge_y)
                        goto skip;
                } while (0);
                {
                    int value = depth + particle->depth;
                    int low = 0;
                    int high = 0xFFFFFF;

                    depth = *Clamp(&value, &low, &high);
                }
                WRITE_VERTEX(edge, &vertex[0], ClearTexture(edge), ClearColor(edge), x0, y0, depth);
                WRITE_VERTEX(first, &vertex[1], ClearTexture(first), SetColor(first, color), x0, y0, depth);
                WRITE_VERTEX(out, &vertex[2], SetTexture(out, bottom), SetColor(out, color), x1, y1, depth);
                WRITE_VERTEX(out, &vertex[3], SetTexture(out, right), SetColor(out, color), x2, y2, depth);
                WRITE_VERTEX(out, &vertex[4], SetTexture(out, corner), SetColor(out, color), x3, y3, depth);
                WRITE_VERTEX(out, &vertex[5], SetTexture(out, corner), ClearColor(out), x3, y3, depth);
                vertex += 6;
            }
skip:
            particle++;
        } while (particle != end);
    }
    return vertex - vertices;
}
