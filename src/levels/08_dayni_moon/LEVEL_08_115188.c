/* RAC5 role
 * Symbol: func_115188
 * Name: BuildSpriteParticleVertices
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Turns lists of particle batches into two-corner sprites. For
 *   every particle it multiplies the position by the view matrix, skips it
 *   when it is nearer than 0.75 or outside the clip limits, and writes two
 *   vertices with texture corners of a 4 by 2 atlas, a neutral colour, the
 *   screen corners and the depth. A particle smaller than 7 units on both axes
 *   is replaced by the last particle of its batch. The return value is the
 *   number of vertices written, and a batch is shortened when the output has
 *   no room left.
 * Evidence: The accepted function at LEVEL_08 0x115670 passes the address of
 *   this function as the draw handler of a particle group with a record size
 *   of 16, which is the particle size read here. The view values come from the
 *   object in the first field of the last argument. What the particles show in
 *   the game is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x115188; one complete USA placement
 */

/* LEVEL_08.REL:0x115188 */
typedef struct {
    float x;
    float y;
    float z;
    unsigned short row;
    unsigned short column;
} Particle;

typedef struct Batch {
    struct Batch *prev;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    float m[4][4];
    char pad40[0x80];
    float centerX;
    float centerY;
    float centerZ;
    float clipX;
    float clipY;
    float sizeX;
    float sizeY;
} View;

typedef struct {
    View *view;
    unsigned short size;
} Sprite;

static inline void SetTexture(Vertex *vertex, unsigned int uv)
{
    vertex->u = uv & 0xFFFF;
    vertex->v = (uv >> 16) & 0xFFFF;
}

int func_115188(Vertex *out, int max, Batch *list, Sprite *sprite)
{
    View *view = sprite->view;
    unsigned int width = sprite->size / 4;
    unsigned int height = sprite->size / 2;
    float centerX = view->centerX;
    float centerY = view->centerY;
    float centerZ = view->centerZ;
    float clipX = view->clipX;
    float clipY = view->clipY;
    float sizeX = view->sizeX;
    float sizeY = view->sizeY;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m02 = view->m[0][2];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m12 = view->m[1][2];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m22 = view->m[2][2];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m32 = view->m[3][2];
    float m33 = view->m[3][3];
    Vertex *vertex = out;
    Vertex *end = out + max;
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Particle *start;
        Particle *last;
        Particle *particle;

        if (end - vertex < batch->count * 2) {
            batch->count = (end - vertex) / 2;
            if (batch->count == 0) {
                continue;
            }
        }
        start = &batch->particles[batch->first];
        last = start + batch->count;
        particle = start;
        do {
            Vertex *corner;
            float px;
            float py;
            float pz;
            float x;
            float y;
            float z;
            float w;
            float inverse;
            float screenX;
            float screenY;
            float scale;
            float halfX;
            float halfY;
            float overX;
            float overY;
            int left;
            int top;
            int right;
            int bottom;
            int depth;
            unsigned int u;
            unsigned int v;
            unsigned int uv0;
            unsigned int uv1;

            py = particle->y;
            pz = particle->z;
            px = particle->x;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 106 of 314 words differ */
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                z = px * m02 + py * m12 + pz * m22 + m32;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 0.75f) {
                    goto next;
                }
                inverse = 1.0f / w;
                screenX = x * inverse;
                screenY = y * inverse;
                scale = inverse * 0.75f;
                halfX = sizeX * scale;
                halfY = sizeY * scale;
                overX = __builtin_fabsf(screenX) - halfX;
                overY = __builtin_fabsf(screenY) - halfY;
                left = centerX + screenX - halfX;
                top = centerY + screenY - halfY;
                right = centerX + screenX + halfX;
                bottom = centerY + screenY + halfY;
                depth = centerZ + z * inverse;
                if (overX > clipX || overY > clipY) {
                    goto next;
                }
                if (right - left >= 7 || bottom - top >= 7) {
                    goto visible;
                }
            } while (0);
            last--;
            *particle = *last;
            continue;

        visible:
            u = width * particle->column;
            v = height * particle->row;
            uv0 = u | v << 16;
            uv1 = (u + width) | (v + height) << 16;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 92 of 314 words differ */
                SetTexture(vertex, uv0);
                vertex->x = left;
                vertex->y = top;
                vertex->z = depth;
                vertex->w = 1.0f;
                vertex->red = 127.5f;
                vertex->green = 127.5f;
                vertex->blue = 127.5f;
                vertex->alpha = 127.5f;
            } while (0);
            corner = vertex + 1;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                SetTexture(corner, uv1);
                corner->x = right;
                corner->y = bottom;
                corner->z = depth;
                corner->q = 1.0f;
                corner->red = 127.5f;
                corner->green = 127.5f;
                corner->blue = 127.5f;
                corner->alpha = 127.5f;
                corner->w = 1.0f;
            } while (0);
            vertex += 2;

        next:
            particle++;
        } while (particle != last);
        batch->count = last - start;
    }
    return vertex - out;
}
