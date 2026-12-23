/* RAC5 role
 * Symbol: func_22EDD0
 * Name: UpdateAndTessellateAttachedSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a particle effect that is attached to an
 *   object. It multiplies the transform of the particle group with the view,
 *   lowers the time of every particle by its step and replaces a particle
 *   whose time is over by the last one. The others are placed by base point
 *   and velocity, get a size that rises and falls over their life, and are
 *   projected to the screen. Each visible particle gives two sprite vertices
 *   in its color. It stores the new batch count and returns the number of
 *   vertices written.
 * Evidence: No direct call exists; LEVEL_08:0x22F4D0 registers this address
 *   for 40-byte particles. Apart from the matrix the body is that of the
 *   accepted LEVEL_08:0x22E690, and func_136510 is the accepted product of an
 *   affine matrix and a 4 by 4 matrix. In OpenRAC/rac-sac-decomp the callback
 *   GCSSHIELD_SparkUpdateAndTesselate builds its matrix in the same way from
 *   the transform of its group. Which effect uses this callback is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x22EDD0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x22EDD0 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float time;
    float step;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
} Particle;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct Affine Affine;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
    char pad_10[4];
    const Affine *transform;
} Batch;

typedef struct {
    Matrix matrix;
    char pad_40[0x80];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
} View;

typedef struct {
    View *view;
    unsigned int texture;
} Settings;

extern void func_136510(Matrix *out, const Affine *left, const Matrix *right);

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

int func_22EDD0(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    unsigned int texture = settings->texture;
    View *view = settings->view;
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Batch *batch;

    {
        Matrix m;
        func_136510(&m, head->transform, &view->matrix);
        m00 = m.m[0][0];
        m01 = m.m[0][1];
        m02 = m.m[0][2];
        m03 = m.m[0][3];
        m10 = m.m[1][0];
        m11 = m.m[1][1];
        m12 = m.m[1][2];
        m13 = m.m[1][3];
        m20 = m.m[2][0];
        m21 = m.m[2][1];
        m22 = m.m[2][2];
        m23 = m.m[2][3];
        m30 = m.m[3][0];
        m31 = m.m[3][1];
        m32 = m.m[3][2];
        m33 = m.m[3][3];
    }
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
            float time = particle->time;
            float x, y, z, size;
            float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            int left, top, right, bottom, depth;
            unsigned int color;

            if (time < 0.0f) {
                last--;
                *particle = *last;
                continue;
            }
            particle->time = time - particle->step;
            x = particle->position.x + particle->velocity.x * time;
            y = particle->position.y + particle->velocity.y * time;
            z = particle->position.z + particle->velocity.z * time;
            size = particle->size * (2.5f * time + -1.5625f * time * time);
            /* Skips the sprite when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 48 bytes longer */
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

            /* Writes the two corners of the sprite. */
            color = particle->color;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 18 of 447 words differ */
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
