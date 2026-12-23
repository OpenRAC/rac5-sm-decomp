/* RAC5 role
 * Symbol: func_13D898
 * Name: UpdateAndTesselateGrowingSprites
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Vertex callback of a particle system. The life of a particle
 *   gives its place along its velocity and its size, which grows with 2.5
 *   times the life minus 1.5625 times its square. The life is lowered by the
 *   rate, and a particle below zero is replaced by the last one of its list.
 *   Each particle in front of the camera and on the screen becomes two sprite
 *   vertices with the texture corners and its color. Returns the number of
 *   vertices written.
 * Evidence: No direct call exists: LEVEL_15:0x13DF60 registers this address
 *   with a record size of 40 bytes. The projection, the screen limits and the
 *   vertex writes are those of the accepted sprite callbacks. Which effect
 *   uses the system is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13D898, LEVEL_21.REL + 0x13D898; 3
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x13D898 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    float life;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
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
    unsigned int corner;
} DrawTarget;

extern float fabsf(float value);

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
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 31 of 433 words differ */
        vertex->s = 0.0f;
        vertex->t = 0.0f;
        SetPosition(vertex, x, y, z);
        SetColor(vertex, color);
    } while (0);
}

static __inline__ void WriteEnd(Vertex *vertex, unsigned int texture, int x, int y, int z, unsigned int color)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        SetTexture(vertex, texture);
        vertex->q = 1.0f;
        SetColor(vertex, color);
        SetPosition(vertex, x, y, z);
    } while (0);
}

int func_13D898(Vertex *vertices, int capacity, ParticleList *head, DrawTarget *target)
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
    unsigned int corner = target->corner;
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        Particle *particle;
        Particle *end;
        int room = limit - vertex;

        if (room < list->count * 2) {
            list->count = room / 2;
            if (list->count == 0)
                continue;
        }
        particle = list->particles + list->first;
        end = particle + list->count;
        do {
            float life = particle->life;
            float growth;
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

            if (life < 0.0f) {
                end--;
                *particle = *end;
                continue;
            }
            growth = 2.5f * life + -1.5625f * life * life;
            px = particle->position.x + particle->velocity.x * life;
            py = particle->position.y + particle->velocity.y * life;
            pz = particle->position.z + particle->velocity.z * life;
            particle->life = life - particle->rate;
            size = particle->size * growth;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 40 bytes longer */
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
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 9 of 433 words differ */
                color = particle->color;
                WriteStart(&vertex[0], left, top, depth, color);
                WriteEnd(&vertex[1], corner, right, bottom, depth, color);
            } while (0);
            vertex += 2;
next:
            particle++;
        } while (particle != end);
        list->count = end - (list->particles + list->first);
    }
    return vertex - vertices;
}
