/* RAC5 role
 * Symbol: func_1E7288
 * Name: UpdateParticleSprites
 * Kind: descriptive
 * Subsystem: Particles / Drawing
 * Confidence: high
 * Behavior: Steps every particle of a list of blocks and writes the sprites
 *   to draw. Each particle loses part of its life; when it is over, the last
 *   particle of the block takes its place. The others move by the velocity of
 *   their kind, and their size and fade follow from the life left. The
 *   position is projected with the matrix of the view; a particle that is too
 *   near or outside the screen is skipped, and each visible one adds two
 *   corner vertices with texture coordinates, color and depth. When the output
 *   buffer has no room for a whole block, the block is shortened to the
 *   particles that fit. Returns the number of vertices written.
 * Evidence: A 48-byte vertex holds two texture coordinates, a scale of 1,
 *   four color values and a screen position; the two vertices of a particle
 *   differ only in the texture corner and the position. The projection divides
 *   by the fourth matrix row, compares the distance to the center of the
 *   screen with two limits, and the buffer size is the second argument. The
 *   names of the structures are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E7288, LEVEL_02.REL + 0x1FBF20,
 *   LEVEL_03.REL + 0x1FF918 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E7288 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u;
    float v;
    float q;
    int pad0C;
    float color[4];
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    char pad00[0x18];
    float size;
    char pad1C[4];
    Vec3 velocity;
    char pad2C[8];
    float growth;
    float fade;
    unsigned int color;
    float alpha;
} Kind;

typedef struct {
    float life;
    Vec3 position;
    Kind *kind;
    float decay;
    float scale;
    unsigned int uv;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[16];
    char pad40[0x80];
    Vec3 center;
    float width;
    float height;
    float scaleX;
    float scaleY;
} View;

typedef struct {
    View *view;
    unsigned short maskU;
    unsigned short maskV;
} Setup;

extern float fabsf(float x);

#define SET_COLOR(vertex, rgba)                                 \
    (vertex)->color[0] = ((rgba) & 0xFF) * 0.5f;                \
    (vertex)->color[1] = (((rgba) & 0xFF00) >> 8) * 0.5f;       \
    (vertex)->color[2] = (((rgba) & 0xFF0000) >> 16) * 0.5f;    \
    (vertex)->color[3] = (((rgba) & 0xFF000000) >> 24) * 0.5f

#define WRITE_LAST_CORNER(vertex, uv, rgba, right, bottom, depth) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 9 of 479 words differ */ \
        Vertex *corner = (vertex);                              \
                                                                \
        corner->u = (uv) & 0xFFFF;                              \
        corner->v = ((uv) >> 16) & 0xFFFF;                      \
        corner->q = 1.0f;                                       \
        SET_COLOR(corner, rgba);                                \
        corner->x = (right);                                    \
        corner->y = (bottom);                                   \
        corner->z = (depth);                                    \
        corner->w = 1.0f;                                       \
    } while (0)

#define WRITE_SPRITE(vertex, uv0, uv1, rgba, left, top, right, bottom, depth) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes longer */ \
        (vertex)->u = (uv0) & 0xFFFF;                           \
        (vertex)->v = ((uv0) >> 16) & 0xFFFF;                   \
        (vertex)->x = (left);                                   \
        (vertex)->y = (top);                                    \
        (vertex)->z = (depth);                                  \
        (vertex)->w = 1.0f;                                     \
        SET_COLOR(vertex, rgba);                                \
        WRITE_LAST_CORNER((vertex) + 1, uv1, rgba, right, bottom, depth); \
    } while (0)

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

int func_1E7288(Vertex *out, int capacity, Block *list, Setup *setup)
{
    View *view = setup->view;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int mask = PackUv(setup->maskU, setup->maskV);
    float centerX = view->center.x;
    float centerY = view->center.y;
    float centerZ = view->center.z;
    float width = view->width;
    float height = view->height;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
    float m00 = view->matrix[0];
    float m01 = view->matrix[1];
    float m02 = view->matrix[2];
    float m03 = view->matrix[3];
    float m10 = view->matrix[4];
    float m11 = view->matrix[5];
    float m12 = view->matrix[6];
    float m13 = view->matrix[7];
    float m20 = view->matrix[8];
    float m21 = view->matrix[9];
    float m22 = view->matrix[10];
    float m23 = view->matrix[11];
    float m30 = view->matrix[12];
    float m31 = view->matrix[13];
    float m32 = view->matrix[14];
    float m33 = view->matrix[15];
    Block *block;

    for (block = list->next; block != list; block = block->next) {
        int room = limit - vertex;
        Particle *particle;
        Particle *end;

        if (room < block->count * 2) {
            block->count = room / 2;
            if (block->count == 0)
                continue;
        }
        particle = block->particles + block->first;
        end = particle + block->count;
        do {
            float life = particle->life - particle->decay;
            Kind *kind = particle->kind;
            float x, y, z;
            float radius;
            float fade;
            float clipX, clipY;
            int left, top, right, bottom, depth;
            unsigned int color;
            unsigned int first;
            unsigned int last;

            if (life < 0.0f) {
                *particle = *--end;
                continue;
            }
            particle->life = life;
            x = particle->position.x + kind->velocity.x;
            y = particle->position.y + kind->velocity.y;
            z = particle->position.z + kind->velocity.z;
            particle->position.x = x;
            particle->position.y = y;
            particle->position.z = z;
            radius = kind->size + kind->growth * life;
            radius *= particle->scale;
            fade = Min(kind->fade * life, 1.0f);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float size;
                float sizeX, sizeY;
                float screenX, screenY;

                if (w < radius)
                    goto next;
                inverse = 1.0f / w;
                screenX = px * inverse;
                size = radius * inverse;
                screenY = py * inverse;
                sizeX = scaleX * size;
                sizeY = scaleY * size;
                clipX = fabsf(screenX) - sizeX;
                left = centerX + screenX - sizeX;
                top = centerY + screenY - sizeY;
                right = centerX + screenX + sizeX;
                bottom = centerY + screenY + sizeY;
                depth = centerZ + pz * inverse;
                clipY = fabsf(screenY) - sizeY;
                if (width < clipX || height < clipY)
                    goto next;
            } while (0);

            color = kind->color | ((int)(kind->alpha * fade) << 24);
            first = particle->uv & mask;
            last = (particle->uv >> 2) & mask;
            WRITE_SPRITE(vertex, first, last, color, left, top, right, bottom, depth);
            vertex += 2;
        next:
            particle++;
        } while (particle != end);
        block->count = end - (block->particles + block->first);
    }
    return vertex - out;
}
