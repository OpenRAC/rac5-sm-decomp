/*
 * Particle ribbon vertex generator. The pinned link yields 2272 of 2392 bytes
 * with the first difference at +0x00 and both sqrtf call sites shifted.
 * Revisit the vector setup and lifetimes before the first normalization.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct TrailSample {
    float reserved_00;
    float fraction;
    float reserved_08[3];
} TrailSample;

typedef struct TrailNode {
    struct TrailNode *prev;
    struct TrailNode *next;
    TrailSample *samples;
    unsigned short first;
    unsigned short count;
} TrailNode;

typedef struct {
    TrailNode head;
    unsigned char reserved_10[4];
    const Vec3 *start;
    const Vec3 *end;
    float start_width;
    float end_width;
    float texture_offset;
    float texture_step;
    float texture_scroll;
    unsigned int start_color;
    unsigned int end_color;
} Trail;

typedef struct {
    float s;
    float t;
    float q;
    float reserved_0C;
    float r;
    float g;
    float b;
    float a;
    Vec3 position;
    float w;
} TrailVertex;

typedef struct {
    unsigned char reserved[0x70];
    Vec3 eye;
} View;

typedef struct {
    View *view;
} DrawContext;

extern int func_0EB6F0(void **output, TrailNode *head, int stride, int float_offset);
extern float sqrtf(float x);

static __inline__ void SetPosition(TrailVertex *vertex, float x, float y, float z)
{
    vertex->position.x = x;
    vertex->position.y = y;
    vertex->position.z = z;
    vertex->w = 1.0f;
}

static __inline__ void SetTextureAndColor(TrailVertex *vertex, float s, float t,
                                         unsigned int color)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
    vertex->r = (float)(color & 0xFFu) * 0.5f;
    vertex->g = (float)((color >> 8) & 0xFFu) * 0.5f;
    vertex->b = (float)((color >> 16) & 0xFFu) * 0.5f;
    vertex->a = (float)(color >> 24) * 0.5f;
}

static __inline__ unsigned int BlendColor(unsigned int start, unsigned int end, float fraction)
{
    float inverse = 1.0f - fraction;
    unsigned int r = (int)((float)(start & 0xFFu) * inverse
                           + (float)(end & 0xFFu) * fraction);
    unsigned int g = (int)((float)((start >> 8) & 0xFFu) * inverse
                           + (float)((end >> 8) & 0xFFu) * fraction);
    unsigned int b = (int)((float)((start >> 16) & 0xFFu) * inverse
                           + (float)((end >> 16) & 0xFFu) * fraction);
    unsigned int a = (int)((float)(start >> 24) * inverse
                           + (float)(end >> 24) * fraction);
    return r | (g << 8) | (b << 16) | (a << 24);
}

int func_109060(TrailVertex *output, int capacity, Trail *trail, DrawContext *draw)
{
    void *hit[2];
    TrailNode *node;
    TrailSample *sample;
    TrailVertex *vertex;
    TrailVertex *last;
    Vec3 direction;
    float length_squared;
    float texture;
    float tail_x;
    float tail_y;
    float tail_z;

    if (!func_0EB6F0(hit, &trail->head, sizeof(TrailSample), 0))
        return 0;
    if (capacity < 4)
        return 0;

    node = hit[0];
    sample = hit[1];
    last = output + capacity - 1;

    direction.x = trail->end->x - trail->start->x;
    direction.y = trail->end->y - trail->start->y;
    direction.z = trail->end->z - trail->start->z;
    length_squared = (direction.x * direction.x + direction.y * direction.y)
                     + direction.z * direction.z;
    if (!(length_squared < 0.0000002384185791015625f)) {
        float inverse_length = 1.0f / sqrtf(length_squared);

        direction.x *= inverse_length;
        direction.y *= inverse_length;
        direction.z *= inverse_length;
    }

    tail_x = 0.0f;
    tail_y = 0.0f;
    tail_z = 0.0f;
    SetTextureAndColor(output, 0.0f, 0.0f, 0);
    SetPosition(output, trail->start->x, trail->start->y, trail->start->z);
    vertex = output + 1;
    trail->texture_offset += trail->texture_scroll;
    texture = trail->texture_offset;

    do {
        int available = (last - vertex) / 2;
        int count = node->count;
        TrailSample *end;

        if (available < count)
            count = available;
        end = sample + count;
        while (sample != end) {
            float fraction = sample->fraction;
            Vec3 center;
            Vec3 delta;
            Vec3 side;
            float width;
            unsigned int color;

            center.x = (trail->end->x - trail->start->x) * fraction + trail->start->x;
            center.y = (trail->end->y - trail->start->y) * fraction + trail->start->y;
            center.z = (trail->end->z - trail->start->z) * fraction + trail->start->z;
            delta.x = center.x - draw->view->eye.x;
            delta.y = center.y - draw->view->eye.y;
            delta.z = center.z - draw->view->eye.z;
            side.x = delta.y * direction.z - delta.z * direction.y;
            side.y = delta.z * direction.x - delta.x * direction.z;
            side.z = delta.x * direction.y - delta.y * direction.x;

            width = trail->start_width + (trail->end_width - trail->start_width) * fraction;
            length_squared = (side.x * side.x + side.y * side.y) + side.z * side.z;
            if (0.000001f < length_squared)
                width /= sqrtf(length_squared);
            side.x *= width;
            side.y *= width;
            side.z *= width;

            color = BlendColor(trail->start_color, trail->end_color, fraction);
            SetTextureAndColor(vertex, texture, 0.0f, color);
            SetPosition(vertex, center.x + side.x, center.y + side.y, center.z + side.z);
            vertex++;
            SetTextureAndColor(vertex, texture, 1.0f, color);
            tail_x = center.x - side.x;
            tail_y = center.y - side.y;
            tail_z = center.z - side.z;
            SetPosition(vertex, tail_x, tail_y, tail_z);
            vertex++;
            texture += trail->texture_step;
            sample++;
        }
        node = node->next;
        if (node == &trail->head)
            break;
        sample = node->samples + node->first;
    } while (1);

    SetPosition(vertex, tail_x, tail_y, tail_z);
    SetTextureAndColor(vertex, 0.0f, 0.0f, 0);
    return vertex + 1 - output;
}
