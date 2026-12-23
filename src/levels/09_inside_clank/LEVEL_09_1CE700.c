/* RAC5 role
 * Symbol: func_1CE700
 * Name: DrawFallingSparks
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a sprite effect. It lowers the time of every
 *   particle by its step and replaces a finished particle by the last one of
 *   the batch. The others fall by the gravity of their kind, move by their
 *   velocity, are projected with the matrix of the view, skipped when they are
 *   too near or off the screen, and written as two sprite vertices whose size
 *   and color fade with the remaining time. Returns the number of vertices
 *   written, never more than the given capacity.
 * Evidence: The accepted LEVEL_03:0x1FD828 registers this address for
 *   records of 40 bytes; no direct call exists. LEVEL_03:0x1FD698 prepares the
 *   kind record with the fade rate at 0x30 and the four color floats at 0x34,
 *   and the projection is the one of the sibling LEVEL_03:0x1FC6D8. The name
 *   of the effect is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1CE700; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1CE700 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    float size;
    char pad_18[0x0C];
    float gravity;
    char pad_28[0x08];
    float fade_rate;
    float red, green, blue, alpha;
} Kind;

typedef struct {
    float time;
    Vec3 position;
    Kind *kind;
    float step;
    Vec3 velocity;
    float scale;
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

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ unsigned int PackColor(const Kind *kind, float fade)
{
    return ((int)(kind->alpha * fade) << 24) | ((int)(kind->blue * fade) << 16) | ((int)(kind->green * fade) << 8) | ((int)(kind->red * fade));
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_1CE700(Vertex *out, int capacity, Batch *head, Settings *settings)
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
            float fade;
            float x, y, z, size, clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            int left, top, right, bottom, depth;
            unsigned int color;

            if (time < 0.0f) {
                last--;
                *particle = *last;
                continue;
            }
            particle->time = time;
            particle->velocity.y += kind->gravity;
            particle->position.x += particle->velocity.x;
            particle->position.y += particle->velocity.y;
            particle->position.z += particle->velocity.z;
            x = particle->position.x;
            y = particle->position.y;
            z = particle->position.z;
            size = time * kind->size;
            size *= particle->scale;
            fade = Min(kind->fade_rate * time, 1.0f);
            /* Skips the sprite when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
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
            color = PackColor(kind, fade);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes shorter */
                vertex->u = 0.0f;
                vertex->v = 0.0f;
                vertex->x = left;
                vertex->y = top;
                vertex->z = depth;
                vertex->w = 1.0f;
                SetColor(vertex, color);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                Vertex *second = vertex + 1;

                second->u = texture & 0xFFFF;
                second->v = (texture >> 16) & 0xFFFF;
                second->q = 1.0f;
                SetColor(second, color);
                second->x = right;
                second->y = bottom;
                second->z = depth;
                second->w = 1.0f;
            } while (0);
            vertex += 2;
        next:
            particle++;
        } while (particle != last);
        batch->count = last - (batch->particles + batch->first);
    }
    return vertex - out;
}
