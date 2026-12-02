/* Emits the two packed sprite vertices and returns the number written.
 *
 * Isolated SN link: 1632/1812 bytes, first difference at +0x0.
 * Compare the liveness of the projection coefficients and the unsigned texture and color conversions.
 */
typedef struct {
    unsigned char reserved_00[8];
    float scale_base;
    float scale_over_life;
} ParticleShape;

typedef struct {
    float life, life_rate;
    float x, y, z;
    unsigned char reserved_14[0xC];
    float size;
    unsigned int color;
    unsigned int texture;
    ParticleShape *shape;
} Particle;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    Particle *particles;
    unsigned short first, count;
} Node;

typedef struct {
    float matrix[16];
    unsigned char reserved_40[0x80];
    float center_x, center_y, center_z;
    float clip_x, clip_y;
    float scale_x, scale_y;
} Projection;

typedef struct {
    Projection *projection;
    unsigned short texture_mask_low, texture_mask_high;
} DrawState;

typedef struct {
    float u, v, texture_w;
    float reserved_0c;
    float red, green, blue, alpha;
    float x, y, z, w;
} SpriteVertex;

static __inline__ void set_color(SpriteVertex *vertex, unsigned int color)
{
    vertex->red = (float)(color & 0xFF) * 0.5f;
    vertex->green = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->blue = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->alpha = (float)(color >> 24) * 0.5f;
}

int func_0FEAD8(SpriteVertex *output, int max_vertices, Node *head, DrawState *draw)
{
    Projection *projection = draw->projection;
    const float *matrix = projection->matrix;
    unsigned int lo = draw->texture_mask_low;
    unsigned int hi = draw->texture_mask_high;
    unsigned int texture_mask = lo | (lo >> 1) | (hi << 16) | (hi << 15);
    SpriteVertex *vertex = output;
    Node *node;

    for (node = head->next; node != head; node = node->next) {
        Particle *first;
        Particle *particle;
        Particle *end;

        if (max_vertices < node->count * 2) {
            node->count = max_vertices / 2;
            if (node->count == 0)
                continue;
        }
        first = node->particles + node->first;
        particle = first;
        end = first + node->count;
        do {
            float age = 1.0f - (particle->life + 1.0f) * particle->life_rate;
            float size = particle->size * (particle->shape->scale_base
                                          + particle->shape->scale_over_life * age);
            float x = (particle->x * matrix[0] + particle->y * matrix[4])
                      + particle->z * matrix[8] + matrix[12];
            float y = (particle->x * matrix[1] + particle->y * matrix[5])
                      + particle->z * matrix[9] + matrix[13];
            float z = (particle->x * matrix[2] + particle->y * matrix[6])
                      + particle->z * matrix[10] + matrix[14];
            float w = (particle->x * matrix[3] + particle->y * matrix[7])
                      + particle->z * matrix[11] + matrix[15];

            if (!(w < size)) {
                float inv_w = 1.0f / w;
                float radius = size * inv_w;
                float half_width = projection->scale_x * radius;
                float half_height = projection->scale_y * radius;
                float screen_x, screen_y;
                int x0, x1, y0, y1, depth;

                x *= inv_w;
                y *= inv_w;
                z *= inv_w;
                screen_x = projection->center_x + x;
                screen_y = projection->center_y + y;
                x0 = (int)(screen_x - half_width);
                y0 = (int)(screen_y - half_height);
                x1 = (int)(screen_x + half_width);
                y1 = (int)(screen_y + half_height);
                depth = (int)(projection->center_z + z);
                if (!(projection->clip_x < __builtin_fabsf(x) - half_width)
                    && !(projection->clip_y < __builtin_fabsf(y) - half_height)) {
                    unsigned int color = particle->color
                                       | ((unsigned int)(int)(age * 255.9f * age) << 24);
                    unsigned int uv0 = particle->texture & texture_mask;
                    unsigned int uv1 = (particle->texture >> 2) & texture_mask;

                    vertex[0].u = (float)(uv0 & 0xFFFF);
                    vertex[0].v = (float)(uv0 >> 16);
                    vertex[0].w = 1.0f;
                    vertex[0].z = (float)depth;
                    vertex[0].x = (float)x0;
                    vertex[0].y = (float)y0;
                    set_color(&vertex[0], color);

                    vertex[1].u = (float)(uv1 & 0xFFFF);
                    vertex[1].v = (float)(uv1 >> 16);
                    vertex[1].texture_w = 1.0f;
                    set_color(&vertex[1], color);
                    vertex[1].z = (float)depth;
                    vertex[1].w = 1.0f;
                    vertex[1].x = (float)x1;
                    vertex[1].y = (float)y1;

                    max_vertices -= 2;
                    vertex += 2;
                }
            }
            ++particle;
        } while (particle != end);
        node->count = particle - (node->particles + node->first);
    }

    return vertex - output;
}
