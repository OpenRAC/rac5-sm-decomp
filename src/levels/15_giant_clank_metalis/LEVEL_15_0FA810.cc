/* RAC5 role
 * Symbol: func_0FA810
 * Name: UpdateDriftingParticleSprites
 * Kind: descriptive
 * Subsystem: Particles / Drawing
 * Confidence: high
 * Behavior: Steps every particle of a list of blocks and writes the sprites
 *   to draw. A particle grows older by one frame; when its life is over, the
 *   last particle of the block takes its place. The others are slowed down,
 *   pulled by gravity and pushed by the wind more and more with age, and they
 *   shrink or grow with the life left. The position is projected with the
 *   matrix of the view; a particle that is too near or outside the screen is
 *   skipped, and each visible one adds two corner vertices whose texture
 *   corners are chosen from eight orientations. Returns the number of vertices
 *   written.
 * Evidence: The table of eight pairs is built from the width and height of
 *   the texture in half-texel units and is indexed by a byte of the particle,
 *   the wind is read once from the world object D_002A8B58, the color takes
 *   its alpha from the square of the life left, and the vertex layout and
 *   projection are those of LEVEL_01:0x1E7288. The names of the structures are
 *   inferred from this use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FA810, LEVEL_21.REL + 0x0FA810; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FA810 */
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
    float gravity;
    float damping;
    float size;
    float growth;
    char pad10[4];
    float windGain;
    float wind;
} Kind;

typedef struct {
    float age;
    float decay;
    Vec3 position;
    Vec3 velocity;
    float scale;
    unsigned int color;
    unsigned char orientation;
    char pad29[3];
    Kind *kind;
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
    unsigned short width;
    unsigned short height;
} Setup;

typedef struct {
    unsigned int first;
    unsigned int last;
} Corners;

typedef struct {
    char pad00[0x44060];
    Vec3 wind;
} World;

extern "C" {
extern World D_002A8B58;
extern float fabsf(float x);
int func_0FA810(Vertex *out, int capacity, Block *list, Setup *setup);
}

#define SET_COLOR(vertex, rgba)                                 \
    (vertex)->color[0] = ((rgba) & 0xFF) * 0.5f;                \
    (vertex)->color[1] = (((rgba) & 0xFF00) >> 8) * 0.5f;       \
    (vertex)->color[2] = (((rgba) & 0xFF0000) >> 16) * 0.5f;    \
    (vertex)->color[3] = (((rgba) & 0xFF000000) >> 24) * 0.5f

#define WRITE_LAST_CORNER(vertex, uv, rgba, right, bottom, depth) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 47 of 624 words differ */ \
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
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 106 of 624 words differ */ \
        (vertex)->u = (uv0) & 0xFFFF;                           \
        (vertex)->v = ((uv0) >> 16) & 0xFFFF;                   \
        (vertex)->x = (left);                                   \
        (vertex)->y = (top);                                    \
        (vertex)->z = (depth);                                  \
        (vertex)->w = 1.0f;                                     \
        SET_COLOR(vertex, rgba);                                \
        WRITE_LAST_CORNER((vertex) + 1, uv1, rgba, right, bottom, depth); \
    } while (0)

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

int func_0FA810(Vertex *out, int capacity, Block *list, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int columns = setup->width;
    unsigned int middleU = columns >> 1;
    unsigned int middleV = setup->height << 15;
    unsigned int middle = middleU | middleV;
    const Corners table[8] = {
        { 0, middle },
        { middleV, middleU },
        { middleU, middleV },
        { middle, 0 },
        { middleU, columns | middleV },
        { middle, columns },
        { columns, middle },
        { columns | middleV, middleU }
    };
    float windX = D_002A8B58.wind.x;
    float windY = D_002A8B58.wind.y;
    float windZ = D_002A8B58.wind.z;
    View *view = setup->view;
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
            float age = particle->age + 1.0f;
            float life = 1.0f - age * particle->decay;
            float x, y, z;
            float radius;
            float clipX, clipY;
            int left, top, right, bottom, depth;
            unsigned int color;
            unsigned int first;
            unsigned int last;
            float velocityX, velocityY, velocityZ;
            float wind;
            float size;
            Kind *kind;

            if (life < 0.0f) {
                *particle = *--end;
                continue;
            }
            particle->age = age;
            kind = particle->kind;
            velocityX = kind->damping * particle->velocity.x;
            velocityY = kind->damping * particle->velocity.y + kind->gravity;
            velocityZ = kind->damping * particle->velocity.z;
            size = kind->size + kind->growth * life;
            wind = kind->wind + kind->windGain * (1.0f - life);
            particle->velocity.x = velocityX;
            particle->velocity.y = velocityY;
            particle->velocity.z = velocityZ;
            x = particle->position.x + velocityX + windX * wind;
            y = particle->position.y + velocityY + windY * wind;
            z = particle->position.z + velocityZ + windZ * wind;
            Set(&particle->position, x, y, z);
            radius = particle->scale * size;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float screenSize;
                float sizeX, sizeY;
                float screenX, screenY;

                if (w < radius)
                    goto next;
                inverse = 1.0f / w;
                screenSize = radius * inverse;
                screenX = px * inverse;
                screenY = py * inverse;
                sizeX = scaleX * screenSize;
                sizeY = scaleY * screenSize;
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

            color = particle->color | ((int)(life * 255.9f * life) << 24);
            first = table[particle->orientation & 7].first;
            last = table[particle->orientation & 7].last;
            WRITE_SPRITE(vertex, first, last, color, left, top, right, bottom, depth);
            vertex += 2;
        next:
            particle++;
        } while (particle != end);
        block->count = end - (block->particles + block->first);
    }
    return vertex - out;
}
