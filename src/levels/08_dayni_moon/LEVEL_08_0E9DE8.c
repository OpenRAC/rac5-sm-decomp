/* RAC5 role
 * Symbol: func_0E9DE8
 * Name: TessellateRotatedTrailQuads
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a sprite trail. In mode 0 it first lets
 *   func_0E9C00 place each particle next to its target object. Every particle
 *   is projected to the screen; when it is in front of the camera and inside
 *   the screen limits, a quad of the trail size, turned by the particle's sine
 *   and cosine, is written as six strip vertices, the first and the last one
 *   clear so that the quads join. Batches that do not fit are shortened. It
 *   returns the number of vertices written.
 * Evidence: LEVEL_01:0x0DD6C8 registers this address with LEVEL_01:0x096948
 *   as the callback of a system with 64-byte particles, the stride used here,
 *   next to the update LEVEL_01:0x0DF980. The view record supplies the matrix,
 *   screen center, limits and scales. In the sister game the callbacks of this
 *   kind have names ending in UpdateAndTesselate; which effect uses this one
 *   is not known. An unused local of 16 bytes keeps the frame layout; no
 *   instruction touches it.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E9DE8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E9DE8 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    float cosine, sine;
    float step_cosine, step_sine;
    Vec3 origin;
    Vec3 position;
    char pad_28[0x18];
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Batch batch;
    char pad_10[4];
    int mode;
    void *source;
    unsigned int color;
    float time;
    float size;
    float height;
    Matrix *target;
} Trail;

typedef struct {
    float m[4][4];
    Matrix camera;
    char pad_80[0x40];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
} View;

typedef struct {
    View *view;
    unsigned short width;
    unsigned short height;
} Settings;

extern void func_0E9C00(Vec3 *out, const Particle *particle, const Matrix *camera, const Matrix *target, float distance);

/* One strip vertex: packed 16-bit texture coordinates, color bytes scaled by one half and a screen position. */
#define SET_VERTEX(vertex, texture, color, px, py, pz)               \
    do {                                                             \
        v = (vertex);                                                \
                                                                     \
        v->u = (float)((texture) & 0xFFFF);                          \
        v->v = (float)(((texture) >> 16) & 0xFFFF);                  \
        v->q = 1.0f;                                                 \
        v->r = (float)((color) & 0xFF) * 0.5f;                       \
        v->g = (float)(((color) & 0xFF00) >> 8) * 0.5f;              \
        v->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f;           \
        v->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f;         \
        v->x = (float)(px);                                          \
        v->y = (float)(py);                                          \
        v->z = (float)(pz);                                          \
        v->w = 1.0f;                                                 \
    } while (0)

int func_0E9DE8(Vertex *out, int capacity, Trail *head, Settings *settings)
{
    View *view = settings->view;
    unsigned int width = settings->width;
    unsigned int height = settings->height << 16;
    unsigned int corner = width | height;
    Vertex *end = out + capacity;
    Vec3 spare; /* unused; the retail frame reserves these 16 bytes */
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    Vertex *vertex = out;
    Batch *batch;

    for (batch = head->batch.next; batch != &head->batch; batch = batch->next) {
        Particle *first;
        Particle *particle;
        Particle *last;
        int room = end - vertex;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0)
                continue;
        }
        first = batch->particles + batch->first;
        last = first + batch->count;
        particle = first;
        do {
            float size = head->size;
            unsigned int color = head->color;
            float x, y, z, clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            float across_x, across_y, along_x, along_y;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;

            if (head->mode == 0)
                func_0E9C00(&particle->position, particle, &settings->view->camera, head->target, size);
            x = particle->position.x;
            y = particle->position.y;
            z = particle->position.z;
            /* Skips the quad when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                clip_x = x * m00 + y * m10 + z * m20 + m30;
                clip_y = x * m01 + y * m11 + z * m21 + m31;
                clip_z = x * m02 + y * m12 + z * m22 + m32;
                clip_w = x * m03 + y * m13 + z * m23 + m33;
                if (clip_w < size)
                    goto next;
                inverse = 1.0f / clip_w;
                radius = size * inverse;
                half_width = scale_x * radius;
                half_height = scale_y * radius;
                screen_x = clip_x * inverse;
                across_y = particle->cosine * half_height;
                across_x = particle->sine * half_width;
                screen_y = clip_y * inverse;
                along_x = particle->cosine * half_width;
                x0 = center_x + screen_x - across_x - along_x;
                along_y = particle->sine * half_height;
                distance_x = __builtin_fabsf(screen_x) - __builtin_fabsf(across_x) - __builtin_fabsf(along_x);
                y0 = center_y + screen_y - across_y + along_y;
                x1 = center_x + screen_x - across_x + along_x;
                distance_y = __builtin_fabsf(screen_y) - __builtin_fabsf(across_y) - __builtin_fabsf(along_y);
                y1 = center_y + screen_y - across_y - along_y;
                x2 = center_x + screen_x + across_x - along_x;
                y2 = center_y + screen_y + across_y + along_y;
                x3 = center_x + screen_x + across_x + along_x;
                y3 = center_y + screen_y + across_y - along_y;
                screen_z = clip_z * inverse;
                depth = center_z + screen_z;
                if (limit_x < distance_x || limit_y < distance_y)
                    goto next;
            } while (0);
            /* Writes the strip of the quad. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 56 of 729 words differ */
                Vertex *v;

                SET_VERTEX(vertex, 0, 0, x0, y0, depth);
                {
                    Vertex *v;

                    SET_VERTEX(vertex + 1, 0, color, x0, y0, depth);
                }
                SET_VERTEX(vertex + 2, height, color, x1, y1, depth);
                SET_VERTEX(vertex + 3, width, color, x2, y2, depth);
                SET_VERTEX(vertex + 4, corner, color, x3, y3, depth);
                SET_VERTEX(vertex + 5, corner, 0, x3, y3, depth);
            } while (0);
            vertex += 6;
        next:
            particle++;
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
