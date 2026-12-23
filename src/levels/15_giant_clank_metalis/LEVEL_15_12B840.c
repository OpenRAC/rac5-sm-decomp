/* RAC5 role
 * Symbol: func_12B840
 * Name: UpdateAndDrawDriftSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a sprite effect. It removes every particle
 *   whose time is below zero, by moving the start of the batch or by copying
 *   the last particle over it. The others lose one time step, fall by the pull
 *   of their motion record and move by their speed and by a global drift
 *   vector that grows with their age. Each particle that is in front of the
 *   camera and on the screen is written as two sprite vertices whose size
 *   shrinks with the remaining time. It returns the number of vertices
 *   written.
 * Evidence: An accepted wrapper passes this function as the callback for
 *   particles of 44 bytes. The drift vector is read from offset 0x44060 of
 *   D_002A8B58, and the projection and clipping are the same as in the other
 *   sprite callbacks. The effect itself is not identified by name.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12B840, LEVEL_21.REL + 0x12B840; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12B840 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    float pull;
    char pad_24[4];
    float drift_change;
    float drift;
} Motion;

typedef struct {
    float time;
    float step;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    Motion *motion;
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

typedef struct {
    char pad_00000[0x44060];
    Vec3 drift;
} World;

extern World D_002A8B58;

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_12B840(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    View *view = settings->view;
    unsigned int texture = settings->texture;
    float drift_x = D_002A8B58.drift.x, drift_y = D_002A8B58.drift.y, drift_z = D_002A8B58.drift.z;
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
        Particle *first;
        Particle *last;
        Particle *particle;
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
            float time = particle->time;

            if (time < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    last--;
                    *particle = *last;
                }
            } else {
                Motion *motion = particle->motion;
                float size, x, y, z, drift, fall;
                float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
                float radius, half_width, half_height, distance_x, distance_y;
                int left, top, right, bottom, level;
                unsigned int color;

                particle->time = time - particle->step;
                drift = motion->drift + motion->drift_change * (1.0f - time);
                fall = particle->velocity.y - motion->pull;
                x = particle->position.x + particle->velocity.x;
                y = particle->position.y + fall;
                z = particle->position.z + particle->velocity.z;
                size = particle->size * time;
                x += drift_x * drift;
                y += drift_y * drift;
                z += drift_z * drift;
                Set(&particle->position, x, y, z);
                particle->velocity.y = fall;
                color = particle->color;
                /* Skips the sprite when it is behind the camera or completely off the screen. */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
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
                    level = center_z + screen_z;
                    distance_x = __builtin_fabsf(screen_x) - half_width;
                    distance_y = __builtin_fabsf(screen_y) - half_height;
                    if (limit_x < distance_x || limit_y < distance_y)
                        goto next;
                } while (0);
                /* Writes the two corners of the sprite. */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 113 of 476 words differ */
                    vertex->u = 0.0f;
                    vertex->v = 0.0f;
                    vertex->x = left;
                    vertex->y = top;
                    vertex->z = level;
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
                        second->z = level;
                        second->w = 1.0f;
                    } while (0);
                } while (0);
                vertex += 2;
            next:
                particle++;
            }
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
