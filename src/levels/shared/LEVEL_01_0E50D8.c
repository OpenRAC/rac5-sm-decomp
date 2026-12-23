/* RAC5 role
 * Symbol: func_0E50D8
 * Name: DrawGrowingSprites
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Draw callback of a particle group. For every live record of the
 *   list it takes the age, at least 0, grows the size with it, projects the
 *   position with the camera matrix and turns the size into screen units.
 *   Records that are too near or outside the view limits are skipped. For the
 *   others it fades the alpha by the age, limited to 255.9, and writes the two
 *   corner vertices of one screen sprite with texture coordinates, color and
 *   depth. The count of a list is cut to the room that is left. Returns the
 *   number of vertices written.
 * Evidence: The arguments are those of the draw call in the particle node
 *   loop: write position, vertex capacity, group and view, whose first word is
 *   the render context. The record of 0x40 bytes is the one filled by
 *   LEVEL_01:0x0E5850 with color, sizes, alpha and packed texture corners.
 *   Matrix, screen center, limits and scales are read from the context at 0x00
 *   and from 0xC0 on. The end point and the speed stored in the record are not
 *   read here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E50D8, LEVEL_02.REL + 0x0EBA68,
 *   LEVEL_03.REL + 0x0E4EC0 and 13 more placements of this source; 16 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0E50D8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    float age;
    float rate;
    Vec3 position;
    Vec3 end;
    unsigned int color;
    float size;
    float growth;
    float speed;
    float scale;
    float alpha;
    unsigned int from;
    unsigned int to;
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
    char pad40[0x80];
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} Context;

typedef struct DrawTarget {
    Context *context;
    unsigned short width;
    unsigned short height;
} DrawTarget;

extern float fabsf(float value);

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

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
    /* The top left corner. */
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes longer */
        SetTexture(vertex, texture);
        SetPosition(vertex, x, y, z);
        SetColor(vertex, color);
    } while (0);

}

static __inline__ void WriteEnd(Vertex *vertex, unsigned int texture, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 29 of 443 words differ */
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 29 of 443 words differ */
            SetTexture(vertex, texture);
            vertex->q = 1.0f;
            SetColor(vertex, color);
            SetPosition(vertex, x, y, z);
        } while (0);
    } while (0);
}

int func_0E50D8(Vertex *vertices, int capacity, ParticleList *head, DrawTarget *target)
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
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *first;
        Particle *particle;
        Particle *end;
        int room = limit - vertex;

        if (room < list->count * 2) {
            list->count = room / 2;
            if (list->count == 0)
                continue;
        }
        first = list->particles + list->first;
        end = first + list->count;
        particle = first;
        do {
            float age = Max(particle->age, 0.0f);
            float size = particle->size + particle->growth * age;
            float px = particle->position.x;
            float py = particle->position.y;
            float pz = particle->position.z;
            int left;
            int right;
            int top;
            int bottom;
            int depth;
            unsigned int color;
            unsigned int from;
            unsigned int to;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 145 of 443 words differ */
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
                depth = (int)mid_z;
                top = (int)(mid_y - half_y);
                right = (int)(mid_x + half_x);
                bottom = (int)(mid_y + half_y);
                if (limit_x < edge_x || limit_y < edge_y)
                    goto next;
            } while (0);
            color = particle->color | (int)Min(particle->alpha * age, 255.9f) << 24;
            from = particle->from;
            to = particle->to;
            WriteStart(&vertex[0], from, left, top, depth, color);
            WriteEnd(&vertex[1], to, right, bottom, depth, color);
            vertex += 2;
next:
            particle++;
        } while (particle != end);
        list->count = end - first;
        list->first = first - list->particles;
    }
    return vertex - vertices;
}
