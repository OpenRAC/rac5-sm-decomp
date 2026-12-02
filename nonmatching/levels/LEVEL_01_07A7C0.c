/* USA particle trail generator. Emits pairs of vertices between two endpoints. */
typedef struct Particle {
    unsigned char unknown00[4];
    float fraction;
    unsigned char unknown08[12];
} Particle;

typedef struct ParticleNode {
    struct ParticleNode *prev;
    struct ParticleNode *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleNode;

typedef struct {
    float u, v, q;
    unsigned char unknown0C[4];
    float color[4];
    float position[4];
} TrailVertex;

typedef struct {
    unsigned char unknown00[0x14];
    const float *start;
    const float *end;
    float near_width;
    float far_width;
    int alpha_step;
    unsigned int near_color;
    unsigned int far_color;
    float u;
    float u_per_pair;
    float u_per_draw;
    unsigned char finished;
} TrailParameters;

typedef struct {
    ParticleNode ring;
    unsigned char unknown10[4];
    TrailParameters trail;
} TrailGroup;

extern int func_0EBDB0(void **output, ParticleNode *head, int stride, int float_offset);
extern float sqrtf(float value);

static __inline__ float squared_length(const float *vector)
{
    return vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2];
}

static __inline__ unsigned int interpolate_channel(unsigned int start, unsigned int end,
                                                    unsigned int shift, float fraction)
{
    unsigned int x = (start >> shift) & 0xFFU;
    unsigned int y = (end >> shift) & 0xFFU;
    return (unsigned int)(int)((float)x * (1.0f - fraction) + (float)y * fraction);
}

static __inline__ void write_color(TrailVertex *vertex, unsigned int color)
{
    vertex->color[0] = (float)(color & 0xFFU) * 0.5f;
    vertex->color[1] = (float)((color >> 8) & 0xFFU) * 0.5f;
    vertex->color[2] = (float)((color >> 16) & 0xFFU) * 0.5f;
    vertex->color[3] = (float)(color >> 24) * 0.5f;
}

static __inline__ void write_end_vertex(TrailVertex *vertex, const float *position)
{
    vertex->u = 0.0f;
    vertex->v = 0.0f;
    vertex->q = 1.0f;
    vertex->color[0] = 0.0f;
    vertex->color[1] = 0.0f;
    vertex->color[2] = 0.0f;
    vertex->color[3] = 0.0f;
    vertex->position[0] = position[0];
    vertex->position[1] = position[1];
    vertex->position[2] = position[2];
    vertex->position[3] = 1.0f;
}

int func_07A7C0(TrailVertex *vertices, int capacity, TrailGroup *group,
                 const void *view)
{
    void *found[2];
    TrailParameters *trail;
    TrailVertex *out;
    TrailVertex *limit;
    ParticleNode *node;
    Particle *particle;
    const float *view_position;
    float direction[3];
    float last_position[3];
    float u;
    float length_squared;
    int alpha;

    if (!func_0EBDB0(found, &group->ring, sizeof(Particle), 0))
        return 0;
    if (capacity < 4)
        return 0;

    node = found[0];
    particle = found[1];
    trail = &group->trail;
    limit = vertices + capacity - 1;
    direction[0] = trail->end[0] - trail->start[0];
    direction[1] = trail->end[1] - trail->start[1];
    direction[2] = trail->end[2] - trail->start[2];
    length_squared = squared_length(direction);
    if (!(length_squared < 0x1p-22f)) {
        float scale = 1.0f / sqrtf(length_squared);
        direction[0] *= scale;
        direction[2] *= scale;
        direction[1] *= scale;
    }
    write_end_vertex(vertices, trail->start);
    out = vertices + 1;
    trail->u += trail->u_per_draw;
    u = trail->u;
    last_position[0] = 0.0f;
    last_position[1] = 0.0f;
    last_position[2] = 0.0f;

    do {
        int count = (limit - out) / 2;
        Particle *end;
        if (count > node->count)
            count = node->count;
        end = particle + count;
        while (particle != end) {
            float fraction = particle->fraction;
            float x = (trail->end[0] - trail->start[0]) * fraction + trail->start[0];
            float y = (trail->end[1] - trail->start[1]) * fraction + trail->start[1];
            float z = (trail->end[2] - trail->start[2]) * fraction + trail->start[2];
            float dx, dy, dz;
            float width;
            float offset[3];
            unsigned int color;

            view_position = (const float *)((const unsigned char *)*(const void *const *)view + 0x70);
            dx = x - view_position[0];
            dy = y - view_position[1];
            dz = z - view_position[2];
            offset[1] = dz * direction[0] - dx * direction[2];
            offset[0] = dy * direction[2] - dz * direction[1];
            offset[2] = dx * direction[1] - dy * direction[0];
            length_squared = squared_length(offset);
            width = trail->near_width + (trail->far_width - trail->near_width) * particle->fraction;
            if (0.000001f < length_squared)
                width /= sqrtf(length_squared);
            offset[0] *= width;
            offset[1] *= width;
            offset[2] *= width;
            fraction = particle->fraction;

            color = interpolate_channel(trail->near_color, trail->far_color, 0, fraction)
                | (interpolate_channel(trail->near_color, trail->far_color, 8, fraction) << 8)
                | (interpolate_channel(trail->near_color, trail->far_color, 16, fraction) << 16)
                | (interpolate_channel(trail->near_color, trail->far_color, 24, fraction) << 24);

            out[0].u = u;
            out[0].v = 0.0f;
            out[0].q = 1.0f;
            write_color(&out[0], color);
            out[0].position[0] = x + offset[0];
            out[0].position[1] = y + offset[1];
            out[0].position[2] = z + offset[2];
            out[0].position[3] = 1.0f;

            out[1].u = u;
            out[1].v = 1.0f;
            out[1].q = 1.0f;
            write_color(&out[1], color);
            last_position[0] = x - offset[0];
            last_position[1] = y - offset[1];
            last_position[2] = z - offset[2];
            out[1].position[0] = last_position[0];
            out[1].position[1] = last_position[1];
            out[1].position[2] = last_position[2];
            out[1].position[3] = 1.0f;

            out += 2;
            ++particle;
            u += trail->u_per_pair;
        }
        node = node->next;
        if (node != &group->ring)
            particle = node->particles + node->first;
    } while (node != &group->ring);

    write_end_vertex(out++, last_position);
    alpha = (trail->near_color >> 24) - trail->alpha_step;
    if (alpha < 0)
        trail->near_color = 0;
    else
        trail->near_color = (trail->near_color & 0x00FFFFFFU) | ((unsigned int)alpha << 24);

    alpha = (trail->far_color >> 24) - trail->alpha_step;
    if (alpha < 0)
        trail->finished = 1;
    else
        trail->far_color = (trail->far_color & 0x00FFFFFFU) | ((unsigned int)alpha << 24);
    return out - vertices;
}

/* The pinned compiler links 2420 of 2516 bytes and differs at entry across 20 placements.
 * Retry after resolving the frame layout and the floating-point lifetimes around the two sqrtf calls.
 */
