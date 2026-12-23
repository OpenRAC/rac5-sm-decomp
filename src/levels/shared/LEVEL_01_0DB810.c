/* RAC5 role
 * Symbol: func_0DB810
 * Name: DrawFadedSprites
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Draw callback of a particle group. It walks the lists of
 *   records. Hidden records and records masked out for the current view are
 *   skipped. A record can be fixed in front of the camera, two forward vectors
 *   away from the eye, or copy its position from a source vector. The alpha is
 *   interpolated between a start and an end value and stored in the color. The
 *   position is projected, records too near or outside the view limits are
 *   dropped, and the depth gets a bias and is limited to 24 bits. When there
 *   is room for two more vertices, one screen sprite over the whole texture of
 *   the target is written. Returns the number of vertices written.
 * Evidence: Same arguments, matrix copy, projection and vertex writes as the
 *   exact draw callback LEVEL_01:0x0E50D8. The view index at 0xE0 of the
 *   context shifts the mask byte 0x45 of the record; the vectors at 0x60 and
 *   0x70 of the context are the forward vector and the eye. The second vertex
 *   takes its texture corner from the width and height at 4 and 6 of the
 *   target.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0DB810, LEVEL_02.REL + 0x0E21A0,
 *   LEVEL_03.REL + 0x0DB5F8 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0DB810 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Particle {
    char pad00[4];
    unsigned char hidden;
    char pad05;
    short depth_bias;
    unsigned int color;
    Vec3 position;
    float size;
    char pad1C[0x14];
    int alpha_start;
    int alpha_end;
    float alpha_time;
    char pad3C[4];
    const Vec3 *source;
    unsigned char on_camera;
    unsigned char view_mask;
    char pad46[0x26];
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleList;

typedef struct Vertex {
    float s;
    float t;
    float q;
    float pad0C;
    float color[4];
    Vec3 position;
    float w;
} Vertex;

typedef struct Context {
    float matrix[4][4];
    char pad40[0x20];
    Vec4 forward;
    Vec4 eye;
    char pad80[0x40];
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
    char padDC[4];
    int view;
} Context;

typedef struct DrawTarget {
    Context *context;
    unsigned short width;
    unsigned short height;
} DrawTarget;

extern float fabsf(float value);

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ int ClampValue(int value, int low, int high)
{
    return *Clamp(&value, &low, &high);
}

static __inline__ int Lerp(int a, int b, float t)
{
    return (int)((float)(b - a) * t) + a;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float k)
{
    out->x += v->x * k;
    out->y += v->y * k;
    out->z += v->z * k;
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

static __inline__ void WriteStart(Vertex *vertex, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        vertex->s = 0.0f;
        vertex->t = 0.0f;
        SetPosition(vertex, x, y, z);
        SetColor(vertex, color);
    } while (0);
}

static __inline__ void WriteEnd(Vertex *vertex, unsigned int texture, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 44 of 461 words differ */
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 44 of 461 words differ */
            SetTexture(vertex, texture);
            vertex->q = 1.0f;
            SetColor(vertex, color);
            SetPosition(vertex, x, y, z);
        } while (0);
    } while (0);
}

int func_0DB810(Vertex *vertices, int capacity, ParticleList *head, DrawTarget *target)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    Context *context = target->context;
    float center_x = context->center_x;
    float center_y = context->center_y;
    float center_z = context->center_z;
    float limit_x = context->limit_x;
    float limit_y = context->limit_y;
    float scale_x = context->scale_x;
    float scale_y = context->scale_y;
    float m00 = context->matrix[0][0];
    float m01 = context->matrix[0][1];
    float m02 = context->matrix[0][2];
    float m03 = context->matrix[0][3];
    float m10 = context->matrix[1][0];
    float m11 = context->matrix[1][1];
    float m12 = context->matrix[1][2];
    float m13 = context->matrix[1][3];
    float m20 = context->matrix[2][0];
    float m21 = context->matrix[2][1];
    float m22 = context->matrix[2][2];
    float m23 = context->matrix[2][3];
    float m30 = context->matrix[3][0];
    float m31 = context->matrix[3][1];
    float m32 = context->matrix[3][2];
    float m33 = context->matrix[3][3];
    unsigned int corner = target->width | target->height << 16;
    ParticleList *list;
    ParticleList *next_list;

    for (list = head->next, next_list = list->next; list != head; list = next_list, next_list = list->next) {
        Particle *particle = list->particles + list->first;
        Particle *end = particle + list->count;

        do {
            float size;
            float px;
            float py;
            float pz;
            int left;
            int right;
            int top;
            int bottom;
            int depth;
            unsigned int color;
            unsigned int alpha;

            if (particle->hidden)
                goto next;
            if (!(particle->view_mask >> target->context->view & 1))
                goto next;
            if (particle->on_camera) {
                Vec4 position;

                Copy4(&position, &target->context->eye);
                AddScaled((Vec3 *)&position, (Vec3 *)&target->context->forward, 2.0f);
                Copy(&particle->position, (Vec3 *)&position);
            } else if (particle->source) {
                Copy(&particle->position, particle->source);
            }
            alpha = Lerp(particle->alpha_start, particle->alpha_end, particle->alpha_time);
            particle->color = (particle->color & 0xFFFFFF) | alpha << 24;
            px = particle->position.x;
            py = particle->position.y;
            pz = particle->position.z;
            size = particle->size;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inverse;
                float radius;
                float half_x;
                float half_y;
                float screen_x;
                float screen_y;
                float screen_z;
                float mid_x;
                float mid_y;
                float mid_z;
                float edge_x;
                float edge_y;

                if (w < size)
                    goto next;
                inverse = 1.0f / w;
                radius = size * inverse;
                screen_x = x * inverse;
                screen_y = y * inverse;
                screen_z = z * inverse;
                half_x = scale_x * radius;
                half_y = scale_y * radius;
                mid_x = center_x + screen_x;
                mid_y = center_y + screen_y;
                mid_z = center_z + screen_z;
                edge_x = fabsf(screen_x) - half_x;
                edge_y = fabsf(screen_y) - half_y;
                left = (int)(mid_x - half_x);
                top = (int)(mid_y - half_y);
                right = (int)(mid_x + half_x);
                bottom = (int)(mid_y + half_y);
                depth = (int)mid_z;
                if (limit_x < edge_x || limit_y < edge_y)
                    goto next;
            } while (0);
            depth = ClampValue(depth + particle->depth_bias, 0, 0xFFFFFF);
            color = particle->color;
            if (limit - vertex < 2)
                goto next;
            WriteStart(&vertex[0], left, top, depth, color);
            WriteEnd(&vertex[1], corner, right, bottom, depth, color);
            vertex += 2;
next:
            particle++;
        } while (particle != end);
    }
    return vertex - vertices;
}
