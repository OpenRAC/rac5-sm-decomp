/* RAC5 role
 * Symbol: func_0FBD88
 * Name: DrawStreakParticles
 * Kind: descriptive
 * Subsystem: Particles / Draw callback
 * Confidence: high
 * Behavior: Draws the particles of one streak effect. For every particle of
 *   every batch it projects the position with the view matrix and builds a
 *   card that is as wide as the particle size times its remaining life and is
 *   stretched along its direction of motion, seen from the camera. Particles
 *   that move straight away from the camera, are too near or lie outside the
 *   view limits are skipped. Each visible particle writes six vertices, the
 *   first and last with an empty color so that the cards join into one strip.
 *   The count of a batch is cut when the vertex buffer is nearly full. The
 *   function returns the number of vertices written.
 * Evidence: The neighbouring LEVEL_01:0x0FCB00 passes this address with a
 *   particle size of 44 bytes to LEVEL_01:0x096948, the call that registers a
 *   particle type, together with the update callback at 0x0FBC28. The output
 *   vertices have the 48-byte layout of the draw list. What effect uses the
 *   type is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FBD88, LEVEL_02.REL + 0x101F38,
 *   LEVEL_03.REL + 0x0FA620 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0FBD88 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    float length;
} Settings;

typedef struct {
    float left;
    float rate;
    Vec3 position;
    Vec3 direction;
    unsigned int color;
    float size;
    const Settings *settings;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 front;
    float pad_2C;
    Vec3 position;
    float pad_3C;
} Frame;

typedef struct {
    float matrix[4][4];
    Frame camera;
    char pad_80[0x40];
    Vec3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    const View *view;
    unsigned short width;
    unsigned short height;
} Context;

typedef struct {
    float s, t, q, pad_0C;
    float color[4];
    Vec3 position;
    float w;
} Vertex;

extern float fabsf(float value);
extern float sqrtf(float value);

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

/* The four macros below write one part of the vertex p. */
#define SET_TEXTURE(uv_) \
    p->s = (float)((uv_) & 0xFFFF); \
    p->t = (float)(((uv_) >> 16) & 0xFFFF);

#define SET_COLOR(c_) \
    p->color[0] = (float)((c_) & 0xFF) * 0.5f; \
    p->color[1] = (float)(((c_) & 0xFF00) >> 8) * 0.5f; \
    p->color[2] = (float)(((c_) & 0xFF0000) >> 16) * 0.5f; \
    p->color[3] = (float)(((c_) & 0xFF000000) >> 24) * 0.5f;

#define CLEAR_COLOR() \
    p->color[0] = 0.0f; \
    p->color[1] = 0.0f; \
    p->color[2] = 0.0f; \
    p->color[3] = 0.0f;

#define SET_POSITION(x_, y_, z_) \
    p->position.x = (float)(x_); \
    p->position.y = (float)(y_); \
    p->position.z = (float)(z_); \
    p->w = 1.0f;

int func_0FBD88(Vertex *vertices, int capacity, Batch *head, const Context *context)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    const View *view = context->view;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int both = width | height;
    float right_x = view->camera.right.x;
    float right_y = view->camera.right.y;
    float right_z = view->camera.right.z;
    float up_x = view->camera.up.x;
    float up_y = view->camera.up.y;
    float up_z = view->camera.up.z;
    float camera_x = view->camera.position.x;
    float camera_y = view->camera.position.y;
    float camera_z = view->camera.position.z;
    float center_x = view->center.x;
    float center_y = view->center.y;
    float center_z = view->center.z;
    float limit_x = view->limit_x;
    float limit_y = view->limit_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->matrix[0][0];
    float m01 = view->matrix[0][1];
    float m02 = view->matrix[0][2];
    float m03 = view->matrix[0][3];
    float m10 = view->matrix[1][0];
    float m11 = view->matrix[1][1];
    float m12 = view->matrix[1][2];
    float m13 = view->matrix[1][3];
    float m20 = view->matrix[2][0];
    float m21 = view->matrix[2][1];
    float m22 = view->matrix[2][2];
    float m23 = view->matrix[2][3];
    float m30 = view->matrix[3][0];
    float m31 = view->matrix[3][1];
    float m32 = view->matrix[3][2];
    float m33 = view->matrix[3][3];
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *particle;
        Particle *end;
        int room = limit - vertex;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0)
                continue;
        }
        particle = batch->particles + batch->first;
        end = particle + batch->count;
        do {
            float least = 0.0f;
            const Settings *settings = particle->settings;
            float px = particle->position.x;
            float py = particle->position.y;
            float pz = particle->position.z;
            float vx = particle->direction.x;
            float vy = particle->direction.y;
            float vz = particle->direction.z;
            float dx = px - camera_x;
            float dy = py - camera_y;
            float dz = pz - camera_z;
            float half_width = particle->size * Max(particle->left, least);
            float axis_x = dy * vz - dz * vy;
            float axis_y = dz * vx - dx * vz;
            float axis_z = dx * vy - dy * vx;
            float square = axis_x * axis_x + axis_y * axis_y + axis_z * axis_z;
            float inverse_distance;
            float length;
            float inverse_length;
            float sine;
            float cosine;
            float half_height;
            unsigned int color;
            Vertex *p;
            int x0, y0, x1, y1, x2, y2, x3, y3;
            int depth;

            if (square < 0.00048828125f)
                goto next;
            inverse_distance = 1.0f / Sqrt(dx * dx + dy * dy + dz * dz);
            length = Sqrt(square);
            inverse_length = 1.0f / length;
            cosine = inverse_length * (axis_x * right_x + axis_y * right_y + axis_z * right_z);
            sine = inverse_length * (axis_x * up_x + axis_y * up_y + axis_z * up_z);
            half_height = length * inverse_distance * settings->length;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inverse;
                float screen_x, screen_y, screen_z;
                float mid_x, mid_y;
                float xa, xb, ya, yb;
                float over_x, over_y;
                float fx0, fy0, fx1, fy1, fx2, fy2, fx3, fy3;

                if (half_height < half_width ? w < half_width : w < half_height)
                    goto next;
                inverse = 1.0f / w;
                screen_x = x * inverse;
                screen_y = y * inverse;
                screen_z = z * inverse;
                mid_x = center_x + screen_x;
                mid_y = center_y + screen_y;
                xa = cosine * (scale_x * (half_width * inverse));
                xb = sine * (scale_x * (half_height * inverse));
                ya = sine * (scale_y * (half_width * inverse));
                yb = cosine * (scale_y * (half_height * inverse));
                over_x = fabsf(screen_x) - fabsf(xa) - fabsf(xb);
                over_y = fabsf(screen_y) - fabsf(ya) - fabsf(yb);
                fx0 = mid_x - xa - xb;
                fy0 = mid_y - ya + yb;
                fx1 = mid_x - xa + xb;
                fy1 = mid_y - ya - yb;
                fx2 = mid_x + xa - xb;
                fy2 = mid_y + ya + yb;
                fx3 = mid_x + xa + xb;
                fy3 = mid_y + ya - yb;
                x0 = (int)fx0;
                y0 = (int)fy0;
                x1 = (int)fx1;
                y1 = (int)fy1;
                x2 = (int)fx2;
                y2 = (int)fy2;
                x3 = (int)fx3;
                y3 = (int)fy3;
                depth = (int)(center_z + screen_z);
                if (over_x > limit_x)
                    goto next;
                if (over_y > limit_y)
                    goto next;
                color = particle->color;
            } while (0);
            {
                Vertex *p = vertex;

                p->s = 0.0f;
                p->t = 0.0f;
                p->q = 1.0f;
                CLEAR_COLOR()
                SET_POSITION(x0, y0, depth)
            }
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 43 of 862 words differ */
                Vertex *p = vertex + 1;

                p->s = 0.0f;
                p->t = 0.0f;
                p->q = 1.0f;
                SET_COLOR(color)
                SET_POSITION(x0, y0, depth)
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                p = vertex + 2;
                SET_TEXTURE(height)
                p->q = 1.0f;
                SET_COLOR(color)
                SET_POSITION(x1, y1, depth)
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 67 of 862 words differ */
                p = vertex + 3;
                SET_TEXTURE(width)
                p->q = 1.0f;
                SET_COLOR(color)
                SET_POSITION(x2, y2, depth)
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 145 of 862 words differ */
                p = vertex + 4;
                SET_TEXTURE(both)
                p->q = 1.0f;
                SET_COLOR(color)
                SET_POSITION(x3, y3, depth)
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 89 of 862 words differ */
                p = vertex + 5;
                SET_TEXTURE(both)
                p->q = 1.0f;
                CLEAR_COLOR()
                SET_POSITION(x3, y3, depth)
            } while (0);
            vertex += 6;
next:
            particle++;
        } while (particle != end);
        batch->count = end - (batch->particles + batch->first);
    }
    return vertex - vertices;
}
