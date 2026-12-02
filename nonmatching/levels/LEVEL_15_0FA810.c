/*
 * 2172 of 2496 bytes, 621 differing words from +0x00.
 * Reopen by proving the eight clear sites and the projected quad output field layout against the particle renderer.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[4][4];
    unsigned char reserved_40[0x80];
    Vec3 screenOffset;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

typedef struct {
    Camera *camera;
    unsigned short u;
    unsigned short v;
} DrawContext;

typedef struct {
    float u, v, q;
    unsigned char reserved_0c[4];
    float color[4];
    float x, y, z, w;
} Vertex;

typedef struct {
    float x0, y0, x1, y1, z;
} ScreenRect;

static __inline__ int project(const Camera *camera, const Vec3 *point,
                               float size, ScreenRect *rect)
{
    float w = ((point->x * camera->m[0][3] + point->y * camera->m[1][3]) +
               point->z * camera->m[2][3]) + camera->m[3][3];
    float x = ((point->x * camera->m[0][0] + point->y * camera->m[1][0]) +
               point->z * camera->m[2][0]) + camera->m[3][0];
    float y = ((point->x * camera->m[0][1] + point->y * camera->m[1][1]) +
               point->z * camera->m[2][1]) + camera->m[3][1];
    float z = ((point->x * camera->m[0][2] + point->y * camera->m[1][2]) +
               point->z * camera->m[2][2]) + camera->m[3][2];
    float inv;
    float rx;
    float ry;
    float cx;
    float cy;

    if (w < size)
        return 0;
    inv = 1.0f / w;
    x *= inv;
    y *= inv;
    z *= inv;
    size *= inv;
    rx = camera->scaleX * size;
    ry = camera->scaleY * size;
    cx = camera->screenOffset.x + x;
    cy = camera->screenOffset.y + y;
    rect->x0 = (float)(int)(cx - rx);
    rect->y0 = (float)(int)(cy - ry);
    rect->x1 = (float)(int)(cx + rx);
    rect->y1 = (float)(int)(cy + ry);
    rect->z = (float)(int)(camera->screenOffset.z + z);
    if (camera->clipX < __builtin_fabsf(x) - rx)
        return 0;
    if (camera->clipY < __builtin_fabsf(y) - ry)
        return 0;
    return 1;
}

static __inline__ void set_position(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

typedef struct {
    float acceleration;
    float damping;
    float size;
    float fadeSize;
    unsigned char reserved_10[4];
    float drag;
    float drift;
} ParticlePreset;

typedef struct {
    float age;
    float decay;
    Vec3 position;
    Vec3 velocity;
    float scale;
    unsigned int color;
    unsigned char uvIndex;
    unsigned char reserved_29[3];
    const ParticlePreset *preset;
} Particle;

typedef struct Page {
    struct Page *prev;
    struct Page *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Page;

typedef struct {
    unsigned int first;
    unsigned int second;
} TexturePair;

typedef struct {
    unsigned char reserved_00[0x8060];
    Vec3 drift;
} ParticleGlobals;

extern ParticleGlobals D_002A8B58;
extern void *memset(void *target, int value, unsigned int size);

static __inline__ void set_color(Vertex *vertex, unsigned int color)
{
    vertex->color[0] = (float)(color & 0xffu) * 0.5f;
    vertex->color[1] = (float)((color >> 8) & 0xffu) * 0.5f;
    vertex->color[2] = (float)((color >> 16) & 0xffu) * 0.5f;
    vertex->color[3] = (float)(color >> 24) * 0.5f;
}

static __inline__ void set_uv(Vertex *vertex, unsigned int uv)
{
    vertex->u = (float)(uv & 0xffffu);
    vertex->v = (float)(uv >> 16);
}

int func_0FA810(Vertex *out, int capacity, Page *head, const DrawContext *context)
{
    Vertex *limit = out + capacity;
    Vertex *vertex = out;
    TexturePair pairs[8];
    TexturePair texture[8];
    const Camera *camera;
    Vec3 drift;
    unsigned int width = context->u;
    unsigned int halfWidth = width >> 1;
    unsigned int halfHeight = (unsigned int)context->v << 15;
    unsigned int middle = halfWidth | halfHeight;
    unsigned int right = width | halfHeight;
    Page *page;
    int budget;

    memset(&pairs[0], 0, sizeof(pairs[0]));
    pairs[0].second = middle;
    memset(&pairs[1], 0, sizeof(pairs[1]));
    pairs[1].first = halfHeight;
    pairs[1].second = halfWidth;
    memset(&pairs[2], 0, sizeof(pairs[2]));
    pairs[2].first = halfWidth;
    pairs[2].second = halfHeight;
    memset(&pairs[3], 0, sizeof(pairs[3]));
    pairs[3].first = middle;
    memset(&pairs[4], 0, sizeof(pairs[4]));
    pairs[4].first = halfWidth;
    pairs[4].second = right;
    memset(&pairs[5], 0, sizeof(pairs[5]));
    pairs[5].first = middle;
    pairs[5].second = width;
    memset(&pairs[6], 0, sizeof(pairs[6]));
    pairs[6].first = width;
    pairs[6].second = middle;
    memset(&pairs[7], 0, sizeof(pairs[7]));
    pairs[7].first = right;
    pairs[7].second = halfWidth;

    for (budget = 0; budget < 8; budget++)
        texture[budget] = pairs[budget];
    drift = D_002A8B58.drift;
    camera = context->camera;
    budget = limit - out;

    for (page = head->next; page != head; page = page->next) {
        Particle *first;
        Particle *end;
        Particle *particle;

        if (budget < page->count * 2) {
            page->count = budget / 2;
            if (page->count == 0)
                continue;
        }

        first = page->particles + page->start;
        end = first + page->count;
        particle = first;
        do {
            float age = particle->age + 1.0f;
            float fade = 1.0f - age * particle->decay;

            if (fade < 0.0f) {
                *particle = *--end;
            } else {
                const ParticlePreset *preset = particle->preset;
                float driftScale = preset->drift + preset->drag * (1.0f - fade);
                float size = particle->scale * (preset->size + preset->fadeSize * fade);
                ScreenRect rect;

                particle->age = age;
                particle->velocity.x = preset->damping * particle->velocity.x;
                particle->velocity.y = preset->damping * particle->velocity.y + preset->acceleration;
                particle->velocity.z = preset->damping * particle->velocity.z;
                particle->position.x = (particle->position.x + particle->velocity.x) +
                                       drift.x * driftScale;
                particle->position.y = (particle->position.y + particle->velocity.y) +
                                       drift.y * driftScale;
                particle->position.z = (particle->position.z + particle->velocity.z) +
                                       drift.z * driftScale;

                if (project(camera, &particle->position, size, &rect)) {
                    const TexturePair *pair = &texture[particle->uvIndex & 7];
                    unsigned int alpha = (unsigned int)((int)((fade * 255.9f) * fade));
                    unsigned int color = particle->color | (alpha << 24);

                    set_uv(&vertex[0], pair->first);
                    set_position(&vertex[0], rect.x0, rect.y0, rect.z);
                    set_color(&vertex[0], color);
                    set_uv(&vertex[1], pair->second);
                    vertex[1].q = 1.0f;
                    set_color(&vertex[1], color);
                    set_position(&vertex[1], rect.x1, rect.y1, rect.z);
                    budget -= 2;
                    vertex += 2;
                }
                particle++;
            }
        } while (particle != end);

        page->count = end - first;
    }

    return vertex - out;
}
