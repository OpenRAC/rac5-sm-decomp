/* RAC5 role
 * Symbol: func_1F7B48
 * Name: UpdateAndTesselateMovingSprites
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Vertex callback of a particle system. It lowers the time of each
 *   particle by its step and moves it by its velocity; a particle below zero
 *   is replaced by the last one of its batch. The size is the product of the
 *   size of its kind and its own size, and the alpha of its color is
 *   multiplied by the remaining time. Each particle in front of the camera and
 *   on the screen becomes two sprite vertices. Returns the number of vertices
 *   written.
 * Evidence: No direct call exists: LEVEL_07:0x1F8320 registers this address
 *   with a record size of 44 bytes. The code follows the accepted callback
 *   LEVEL_07:0x1F72F8 of the same module. Which effect uses the system is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1F7B48; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1F7B48 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    float size;
} Kind;

typedef struct {
    float time;
    Vec3 position;
    Kind *kind;
    float step;
    Vec3 velocity;
    unsigned int color;
    float size;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float m[4][4];
    char pad_40[0x80];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
} View;

typedef struct {
    View *view;
    unsigned short width;
    unsigned short height;
} Settings;

static __inline__ unsigned int Alpha(unsigned int color)
{
    return (color >> 24) & 0xFF;
}

static __inline__ unsigned int SetAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void SetTexture(Vertex *vertex, unsigned int packed)
{
    vertex->u = (float)(packed & 0xFFFF);
    vertex->v = (float)(packed >> 16 & 0xFFFF);
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void SetPosition(Vertex *vertex, int x, int y, int z)
{
    vertex->x = (float)x;
    vertex->y = (float)y;
    vertex->z = (float)z;
    vertex->w = 1.0f;
}

static __inline__ void WriteStart(Vertex *vertex, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        vertex->u = 0.0f;
        vertex->v = 0.0f;
        SetPosition(vertex, x, y, z);
        SetColor(vertex, color);
    } while (0);
}

static __inline__ void WriteEnd(Vertex *vertex, unsigned int texture, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 21 of 460 words differ */
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 21 of 460 words differ */
            SetTexture(vertex, texture);
            vertex->q = 1.0f;
            SetColor(vertex, color);
            SetPosition(vertex, x, y, z);
        } while (0);
    } while (0);
}

int func_1F7B48(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    View *view = settings->view;
    unsigned int texture = settings->width | (settings->height << 16);
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *particle;
        Particle *last;
        int room = end - vertex;

        if (room < batch->count * 2) {
            batch->count = room / 2;
            if (batch->count == 0)
                continue;
        }
        particle = batch->particles + batch->first;
        last = particle + batch->count;
        do {
            Kind *kind = particle->kind;
            float time = particle->time - particle->step;
            float x, y, z, size, clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            int left, top, right, bottom, depth;
            unsigned int color;

            if (time < 0.0f) {
                last--;
                *particle = *last;
                continue;
            }
            x = particle->position.x + particle->velocity.x;
            y = particle->position.y + particle->velocity.y;
            z = particle->position.z + particle->velocity.z;
            particle->time = time;
            particle->position.x = x;
            particle->position.y = y;
            particle->position.z = z;
            size = kind->size;
            size *= particle->size;
            /* Skips the sprite when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes longer */
                clip_x = x * m00 + y * m10 + z * m20 + m30;
                clip_y = x * m01 + y * m11 + z * m21 + m31;
                clip_z = x * m02 + y * m12 + z * m22 + m32;
                clip_w = x * m03 + y * m13 + z * m23 + m33;
                if (clip_w < size)
                    goto next;
                inverse = 1.0f / clip_w;
                screen_x = clip_x * inverse;
                screen_y = clip_y * inverse;
                screen_z = clip_z * inverse;
                radius = size * inverse;
                half_width = scale_x * radius;
                half_height = scale_y * radius;
                left = center_x + screen_x - half_width;
                top = center_y + screen_y - half_height;
                right = center_x + screen_x + half_width;
                bottom = center_y + screen_y + half_height;
                depth = center_z + screen_z;
                distance_x = __builtin_fabsf(screen_x) - half_width;
                distance_y = __builtin_fabsf(screen_y) - half_height;
                if (limit_x < distance_x || limit_y < distance_y)
                    goto next;
            } while (0);
            color = SetAlpha(particle->color, (int)(Alpha(particle->color) * time));
            WriteStart(&vertex[0], left, top, depth, color);
            WriteEnd(&vertex[1], texture, right, bottom, depth, color);
            vertex += 2;
        next:
            particle++;
        } while (particle != last);
        batch->count = last - (batch->particles + batch->first);
    }
    return vertex - out;
}
