/* RAC5 role
 * Symbol: func_0FE170
 * Name: DrawEnvelopeSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a sprite effect. For every particle it
 *   computes the size and the color from the envelope the particle points to
 *   and from its remaining time, projects the position with the view matrix
 *   and skips it when it lies behind the camera or completely off the screen.
 *   For each visible one it writes two sprite vertices with a clamped depth.
 *   It returns the number of vertices written and shortens a batch that does
 *   not fit in the space left.
 * Evidence: An accepted wrapper registers this function as the draw callback
 *   of a particle record of 20 bytes. The envelope fields read here are the
 *   ones that an accepted setup function prepares: base size and change, base
 *   colors and changes, alpha change and inverse remaining time.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FE170, LEVEL_02.REL + 0x104320,
 *   LEVEL_03.REL + 0x0FCA08 and 16 more placements of this source; 19 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0FE170 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float duration;
    float size_end;
    float size_start;
    unsigned int color_end;
    unsigned int color_start;
    int depth_offset;
    float elapsed;
    float rate;
    float size;
    float size_change;
    float red;
    float red_change;
    float green;
    float green_change;
    float blue;
    float blue_change;
    float alpha_change;
    float fade_rate;
} Envelope;

typedef struct {
    float time;
    Vec3 position;
    Envelope *envelope;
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
    unsigned int texture;
} Settings;

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ int MinInt(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int MaxInt(int a, int b)
{
    return a >= b ? a : b;
}

static __inline__ int Clamp(int value, int low, int high)
{
}

static __inline__ unsigned int Pack(int red, int green, int blue, int alpha)
{
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_0FE170(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    View *view = settings->view;
    unsigned int texture = settings->texture;
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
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
            Envelope *envelope = particle->envelope;
            float time = Max(particle->time, 0.0f);
            float x = particle->position.x;
            float y = particle->position.y;
            float z = particle->position.z;
            float size = envelope->size + envelope->size_change * time;
            float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            int left, top, right, bottom, level, depth;
            unsigned int color;
            float fade, red, green, blue, alpha;

            /* Skips the sprite when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                clip_x = x * m00 + y * m10 + z * m20 + m30;
                clip_y = x * m01 + y * m11 + z * m21 + m31;
                clip_z = x * m02 + y * m12 + z * m22 + m32;
                clip_w = x * m03 + y * m13 + z * m23 + m33;
                if (clip_w < size)
                    goto next;
                inverse = 1.0f / clip_w;
                radius = size * inverse;
                screen_x = clip_x * inverse;
                screen_y = clip_y * inverse;
                screen_z = clip_z * inverse;
                half_width = scale_x * radius;
                half_height = scale_y * radius;
                left = center_x + screen_x - half_width;
                top = center_y + screen_y - half_height;
                right = center_x + screen_x + half_width;
                bottom = center_y + screen_y + half_height;
                level = center_z + screen_z;
                distance_x = __builtin_fabsf(screen_x) - half_width;
                distance_y = __builtin_fabsf(screen_y) - half_height;
                if (limit_x < distance_x || limit_y < distance_y)
                    goto next;
            } while (0);
            depth = MinInt(level + envelope->depth_offset, 0xFFFFFF);
            if (depth < 0)
                depth = 0;
            fade = Min(envelope->fade_rate * time, 1.0f);
            red = envelope->red + envelope->red_change * fade;
            green = envelope->green + envelope->green_change * fade;
            blue = envelope->blue + envelope->blue_change * fade;
            alpha = envelope->alpha_change * fade;
            color = ((int)alpha << 24) | ((int)blue << 16) | ((int)green << 8) | (int)red;
            /* Writes the two corners of the sprite. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                vertex->u = 0.0f;
                vertex->v = 0.0f;
                vertex->x = left;
                vertex->y = top;
                vertex->z = depth;
                vertex->w = 1.0f;
                SetColor(vertex, color);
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
            } while (0);
            vertex += 2;
        next:
            particle++;
        } while (particle != last);
    }
    return vertex - out;
}
