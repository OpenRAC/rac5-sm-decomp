/* RAC5 role
 * Symbol: func_17D3C0
 * Name: TesselateMovingSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a sprite effect. Every particle lies between
 *   its start and its end point at the fraction given by its time. Its size
 *   goes from the start size to the middle size and then to the end size, and
 *   its alpha falls to zero after the fade time. Particles behind the camera
 *   or off the screen are skipped; the others are written as two sprite
 *   vertices with the texture size as texture position. Writes back the count
 *   of each batch and returns the number of vertices, never more than the
 *   given capacity.
 * Evidence: LEVEL_01:0x1D4450 registers this address as the callback of a
 *   particle system with 60-byte records, and LEVEL_01:0x1D41F8 and
 *   LEVEL_01:0x1D4320 fill those records with two points and a source block.
 *   The view fields and the off-screen test agree with the UpdateAndTesselate
 *   callbacks of OpenRAC/rac-sac-decomp. The time itself is not advanced here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x17D3C0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x17D3C0 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 start;
    Vec3 end;
    char pad_18[8];
    float start_size;
    float middle_size;
    float end_size;
    unsigned int color;
    float middle_time;
    float time;
    float fade_time;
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

extern float func_17CF00(float whole, float scale, float part);

static __inline__ float Interpolate(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void GetPosition(Vec3 *out, const Particle *particle)
{
    float time = particle->time;

    out->x = Interpolate(particle->start.x, particle->end.x, time);
    out->y = Interpolate(particle->start.y, particle->end.y, time);
    out->z = Interpolate(particle->start.z, particle->end.z, time);
}

static __inline__ unsigned int GetFadedColor(const Particle *particle, float amount)
{
    float alpha = (particle->color >> 24) & 0xFF;

    return (particle->color & 0xFFFFFF) | ((int)Interpolate(alpha, 0.0f, amount) << 24);
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_17D3C0(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    View *view = settings->view;
    unsigned int texture = settings->width | (settings->height << 16);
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
        Particle *first;
        Particle *last;
        int room = end - vertex;

        if (room < batch->count * 2) {
            batch->count = room / 2;
            if (batch->count == 0)
                continue;
        }
        first = batch->particles + batch->first;
        last = first + batch->count;
        particle = first;
        do {
            Vec3 position;
            float size, clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            int left, top, right, bottom, depth;
            unsigned int color;

            GetPosition(&position, particle);
            if (particle->time < particle->middle_time)
                size = Interpolate(particle->start_size, particle->middle_size, func_17CF00(particle->middle_time, 1.0f, particle->time));
            else
                size = Interpolate(particle->middle_size, particle->end_size, (particle->time - particle->middle_time) / (1.0f - particle->middle_time));
            color = particle->color;
            if (particle->time > particle->fade_time)
                color = GetFadedColor(particle, (particle->time - particle->fade_time) / (1.0f - particle->fade_time));
            /* Skips the sprite when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                clip_x = position.x * m00 + position.y * m10 + position.z * m20 + m30;
                clip_y = position.x * m01 + position.y * m11 + position.z * m21 + m31;
                clip_z = position.x * m02 + position.y * m12 + position.z * m22 + m32;
                clip_w = position.x * m03 + position.y * m13 + position.z * m23 + m33;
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
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 24 of 509 words differ */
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
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
