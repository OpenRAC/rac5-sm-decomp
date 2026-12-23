/* RAC5 role
 * Symbol: func_0FA608
 * Name: DrawDoubleSpriteParticles
 * Kind: descriptive
 * Subsystem: Particles / Sprite geometry
 * Confidence: high
 * Behavior: Batch callback of an effect whose particles are drawn as two
 *   sprites with one center. For every particle it derives two sizes from its
 *   elapsed time and its settings, projects the position to the screen, skips
 *   it when it is in front of the near distance or outside the screen limits,
 *   and writes two vertices for a colored sprite and two for a gray one. The
 *   alpha of the colored sprite grows with the square of the time while the
 *   gray one fades. It stores the reduced count of a batch that does not fit
 *   and returns the number of vertices written.
 * Evidence: The accepted caller at 0x0FB1E0 registers this address with a
 *   record size of 56 bytes, which is the step of the particle loop. The view,
 *   batch and vertex layouts are those of the sister callbacks at 0x0E50D8 and
 *   0x0E5B20, and the four parameters are those of the UpdateAndTesselate
 *   callbacks in OpenRAC/rac-sac-decomp. The texture corners are selected by
 *   bit pairs of the word at 0x30; the names of the settings fields are
 *   inferred from their use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FA608, LEVEL_02.REL + 0x1007B8,
 *   LEVEL_03.REL + 0x0F8EA0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0FA608 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[8];
    float inner_end;
    float inner_start;
    float outer_end;
    float outer_start;
    float fade;
} Settings;

typedef struct {
    float time;
    float delay;
    Vec3 position;
    char pad_14[0xC];
    float size;
    unsigned int color;
    float light;
    float light_rate;
    unsigned int corners;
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
    float matrix[4][4];
    char pad_40[0x80];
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

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void SetTexture(Vertex *vertex, unsigned int packed)
{
    vertex->s = (float)(packed & 0xFFFF);
    vertex->t = (float)(packed >> 16 & 0xFFFF);
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->color[0] = (float)(color & 0xFF) * 0.5f;
    vertex->color[1] = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->color[2] = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->color[3] = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void SetPosition(Vertex *vertex, int x, int y, int z)
{
    vertex->position.x = (float)x;
    vertex->position.y = (float)y;
    vertex->position.z = (float)z;
    vertex->w = 1.0f;
}

static __inline__ void WriteStart(Vertex *vertex, unsigned int texture, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        SetTexture(vertex, texture);
        SetPosition(vertex, x, y, z);
        SetColor(vertex, color);
    } while (0);
}

/* Writes the second vertex of the pair that starts at vertex. */
static __inline__ void WriteEnd(Vertex *vertex, unsigned int texture, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 95 of 758 words differ */
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 95 of 758 words differ */
            Vertex *second = vertex + 1;

            SetTexture(second, texture);
            second->q = 1.0f;
            SetColor(second, color);
            SetPosition(second, x, y, z);
        } while (0);
    } while (0);
}

int func_0FA608(Vertex *vertices, int capacity, Batch *head, const Context *context)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    const View *view = context->view;
    unsigned int width = context->width;
    unsigned int height = context->height;
    unsigned int mask = width | (width >> 1) | (height << 16) | (height << 15);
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

        if (room < batch->count * 4) {
            batch->count = (unsigned int)room >> 2;
            if (batch->count == 0)
                continue;
        }
        particle = batch->particles + batch->first;
        end = particle + batch->count;
        do {
            const Settings *settings = particle->settings;
            float time = particle->time - particle->delay;
            float inner = particle->size * (settings->inner_start + (settings->inner_end - settings->inner_start) * time);
            float outer = particle->size * (settings->outer_start + (settings->outer_end - settings->outer_start) * time);
            float px = particle->position.x;
            float py = particle->position.y;
            float pz = particle->position.z;
            int left, top, right, bottom;
            int outer_left, outer_top, outer_right, outer_bottom;
            int depth;
            unsigned int corners;
            unsigned int from, to, outer_from, outer_to;
            unsigned int color, outer_color;
            float fade;
            float alpha;
            int light;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inverse;
                float radius, outer_radius;
                float half_x, half_y;
                float outer_half_x, outer_half_y;
                float screen_x, screen_y, screen_z;
                float mid_x, mid_y, mid_z;
                float over_x, over_y, outer_over_x, outer_over_y;

                if (w < inner)
                    goto next;
                inverse = 1.0f / w;
                radius = inner * inverse;
                screen_y = y * inverse;
                outer_radius = outer * inverse;
                outer_half_x = scale_x * outer_radius;
                screen_z = z * inverse;
                screen_x = x * inverse;
                half_x = scale_x * radius;
                half_y = scale_y * radius;
                mid_x = center_x + screen_x;
                outer_half_y = scale_y * outer_radius;
                left = (int)(mid_x - half_x);
                mid_y = center_y + screen_y;
                top = (int)(mid_y - half_y);
                over_y = fabsf(screen_y) - half_y;
                over_x = fabsf(screen_x) - half_x;
                outer_over_y = fabsf(screen_y) - outer_half_y;
                right = (int)(mid_x + half_x);
                bottom = (int)(mid_y + half_y);
                outer_over_x = fabsf(screen_x) - outer_half_x;
                outer_left = (int)(mid_x - outer_half_x);
                mid_z = center_z + screen_z;
                outer_top = (int)(mid_y - outer_half_y);
                outer_right = (int)(mid_x + outer_half_x);
                outer_bottom = (int)(mid_y + outer_half_y);
                depth = (int)mid_z;
                if (limit_x < over_x || limit_y < over_y)
                    goto next;
                if (limit_x < outer_over_x || limit_y < outer_over_y)
                    goto next;
            } while (0);
            corners = particle->corners;
            fade = Min(time * settings->fade, 1.0f);
            from = corners & mask;
            light = (int)(particle->light + time * particle->light_rate);
            alpha = 255.9f * time * time;
            to = corners >> 2 & mask;
            outer_from = corners >> 4 & mask;
            outer_to = corners >> 6 & mask;
            color = particle->color | (int)alpha << 24;
            outer_color = (int)((255.9f - alpha) * fade) << 24 | light << 16 | light << 8 | light;
            WriteStart(vertex, from, left, top, depth, color);
            WriteEnd(vertex, to, right, bottom, depth, color);
            vertex += 2;
            WriteStart(vertex, outer_from, outer_left, outer_top, depth, outer_color);
            WriteEnd(vertex, outer_to, outer_right, outer_bottom, depth, outer_color);
            vertex += 2;
next:
            particle++;
        } while (particle != end);
        batch->count = end - (batch->particles + batch->first);
    }
    return vertex - vertices;
}
