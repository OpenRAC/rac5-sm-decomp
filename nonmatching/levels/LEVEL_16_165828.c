/*
 * 1064 of 1224 bytes, 304 differing words from +0x00.
 * Reopen by recovering live single-precision values and integer conversions at the projection and output loop boundary.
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
    unsigned char reserved_00[4];
    float size;
    float distance;
    unsigned char reserved_0c[8];
    int segments;
    unsigned char reserved_18[0x0c];
    float fadeRate;
    float sizeStep;
    float distanceStep;
    Vec3 origin;
} Sequence;

typedef struct {
    float elapsed;
    Vec3 direction;
    unsigned char reserved_10[4];
    Sequence *sequence;
} Particle;

typedef struct Page {
    struct Page *prev;
    struct Page *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Page;

static __inline__ void set_constant_color(Vertex *vertex)
{
    vertex->color[0] = 128.0f;
    vertex->color[1] = 128.0f;
    vertex->color[2] = 128.0f;
    vertex->color[3] = 128.0f;
}

int func_165828(Vertex *out, int capacity, Page *head, const DrawContext *context)
{
    Vertex *vertex = out;
    const Camera *camera = context->camera;
    Page *page;
    int budget = capacity >> 1;

    for (page = head->next; page != head; page = page->next) {
        Particle *first = page->particles + page->start;
        Particle *end = first + page->count;
        Particle *particle = first;

        do {
            const Sequence *sequence = particle->sequence;
            float elapsed = (particle->elapsed + 0.0f +
                             __builtin_fabsf(0.0f - particle->elapsed)) * 0.5f;
            float fade = ((sequence->fadeRate + 1.0f) -
                          __builtin_fabsf(1.0f - sequence->fadeRate)) * 0.5f;
            float size = sequence->size * fade;
            float sizeStep = sequence->sizeStep * fade;
            int segments = sequence->segments;
            Vec3 point;
            Vec3 step;

            if (0.975f < elapsed)
                segments /= 2;
            if (budget < segments) {
                end = particle;
                break;
            }

            step.x = particle->direction.x * sequence->distanceStep;
            step.y = particle->direction.y * sequence->distanceStep;
            step.z = particle->direction.z * sequence->distanceStep;
            point = sequence->origin;
            budget -= segments;

            do {
                ScreenRect rect;

                if (project(camera, &point, size, &rect)) {
                    vertex[0].u = 0.0f;
                    vertex[0].v = 0.0f;
                    set_position(&vertex[0], rect.x0, rect.y0, rect.z);
                    set_constant_color(&vertex[0]);
                    vertex[1].u = (float)(unsigned int)context->u;
                    vertex[1].v = (float)(unsigned int)context->v;
                    set_position(&vertex[1], rect.x1, rect.y1, rect.z);
                    vertex[1].q = 1.0f;
                    set_constant_color(&vertex[1]);
                    vertex += 2;
                }

                if (--segments == 0)
                    break;
                size += sizeStep;
                point.x += step.x;
                point.y += step.y;
                point.z += step.z;
            } while (1);

            particle++;
        } while (particle != end);

        page->count = end - first;
    }

    return vertex - out;
}
