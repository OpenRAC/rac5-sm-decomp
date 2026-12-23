/* RAC5 role
 * Symbol: func_0759B8
 * Name: DrawTurnedParticles
 * Kind: descriptive
 * Subsystem: Particles / Drawing
 * Confidence: high
 * Behavior: Writes the vertices of all visible particles of a list and
 *   returns their number. Each particle position is projected with the matrix
 *   of the view. A particle is left out when it is hidden, nearer than its
 *   size, completely outside the clip limits, or when fewer than six vertices
 *   are free in the buffer. The others become a square on the screen that is
 *   turned by the stored sine and cosine. Its depth plus a bias is limited to
 *   24 bits and the corners carry the size of the texture. The first and last
 *   vertex are transparent, so that the squares form one strip. Writes back
 *   the count of each list and clears D_0014B018.
 * Evidence: The accepted LEVEL_01:0x093988 requests records of 0x6C bytes
 *   with this body as callback and sets the field at 0x20 to 1, which is the
 *   cosine of an unturned particle. The projection is the same code as
 *   LEVEL_01 0x09B4A8 and the list loop and the write to D_0014B018 are the
 *   same as in LEVEL_01 0x092628.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0759B8, LEVEL_21.REL + 0x0759B8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0759B8 */
struct Vec3 {
    float x, y, z;
};

struct Vertex {
    float s, t, q;
    float pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
};

struct Sprite {
    char pad00[4];
    unsigned char hidden;
    char pad05;
    short depthOffset;
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    char pad24[0x48];
};

struct SpriteList {
    SpriteList *previous;
    SpriteList *next;
    Sprite *sprites;
    unsigned short first;
    unsigned short count;
};

struct Screen {
    float matrix[4][4];
    char pad40[0x80];
    Vec3 center;
    float halfWidth;
    float halfHeight;
    float scaleX;
    float scaleY;
};

struct SpriteSetup {
    const Screen *screen;
    unsigned short textureWidth;
    unsigned short textureHeight;
};

extern "C" {
extern int D_0014B018;
extern float fabsf(float x);
int func_0759B8(Vertex *vertices, int capacity, SpriteList *head, const SpriteSetup *setup);
}

template <class T> inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}

/* The two halves of a texture coordinate pair. */
#define SET_TEXTURE(VERTEX, UV)                                     \
    (VERTEX)->s = (UV) & 0xFFFF;                                    \
    (VERTEX)->t = ((UV) >> 16) & 0xFFFF;                            \
    (VERTEX)->q = 1.0f

/* The four bytes of a color, scaled by one half. */
#define SET_COLOR(VERTEX, COLOR)                                    \
    (VERTEX)->red = ((COLOR) & 0xFF) * 0.5f;                        \
    (VERTEX)->green = (((COLOR) & 0xFF00) >> 8) * 0.5f;             \
    (VERTEX)->blue = (((COLOR) & 0xFF0000) >> 16) * 0.5f;           \
    (VERTEX)->alpha = (((COLOR) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(VERTEX, X, Y, Z)                               \
    (VERTEX)->x = (X);                                              \
    (VERTEX)->y = (Y);                                              \
    (VERTEX)->z = (Z);                                              \
    (VERTEX)->w = 1.0f

/* The first two vertices keep their own pointer. */
#define SET_FIRST(VERTEX, UV, COLOR, X, Y, Z)                       \
    do {                                                            \
        Vertex *first = (VERTEX);                                   \
                                                                    \
        SET_TEXTURE(first, UV);                                     \
        SET_COLOR(first, COLOR);                                    \
        SET_POSITION(first, X, Y, Z);                               \
    } while (0)

#define SET_NEXT(VERTEX, UV, COLOR, X, Y, Z)                        \
    do {                                                            \
        corner = (VERTEX);                                          \
        SET_TEXTURE(corner, UV);                                    \
        SET_COLOR(corner, COLOR);                                   \
        SET_POSITION(corner, X, Y, Z);                              \
    } while (0)

int func_0759B8(Vertex *vertices, int capacity, SpriteList *head, const SpriteSetup *setup)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    const Screen *screen = setup->screen;
    unsigned int uvRight = setup->textureWidth;
    unsigned int uvBottom = setup->textureHeight << 16;
    unsigned int uvBoth = uvRight | uvBottom;
    float centerX = screen->center.x;
    float centerY = screen->center.y;
    float centerZ = screen->center.z;
    float halfWidth = screen->halfWidth;
    float halfHeight = screen->halfHeight;
    float scaleX = screen->scaleX;
    float scaleY = screen->scaleY;
    float m00 = screen->matrix[0][0];
    float m01 = screen->matrix[0][1];
    float m02 = screen->matrix[0][2];
    float m03 = screen->matrix[0][3];
    float m10 = screen->matrix[1][0];
    float m11 = screen->matrix[1][1];
    float m12 = screen->matrix[1][2];
    float m13 = screen->matrix[1][3];
    float m20 = screen->matrix[2][0];
    float m21 = screen->matrix[2][1];
    float m22 = screen->matrix[2][2];
    float m23 = screen->matrix[2][3];
    float m30 = screen->matrix[3][0];
    float m31 = screen->matrix[3][1];
    float m32 = screen->matrix[3][2];
    float m33 = screen->matrix[3][3];
    SpriteList *list;
    SpriteList *next;

    for (list = head->next, next = list->next; list != head; list = next, next = list->next) {
        Sprite *sprite = list->sprites + list->first;
        Sprite *end = sprite + list->count;

        do {
            if (!sprite->hidden) {
                float py = sprite->position.y;
                float pz = sprite->position.z;
                float size = sprite->size;
                float px = sprite->position.x;
                float cosine = sprite->cosine;
                float sine = sprite->sine;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    float x = px * m00 + py * m10 + pz * m20 + m30;
                    float y = px * m01 + py * m11 + pz * m21 + m31;
                    float z = px * m02 + py * m12 + pz * m22 + m32;
                    float w = px * m03 + py * m13 + pz * m23 + m33;

                    if (!(w < size)) {
                        float scale = 1.0f / w;
                        float extent = size * scale;
                        float viewX = x * scale;
                        float viewY = y * scale;
                        float viewZ = z * scale;
                        float width = scaleX * extent;
                        float height = scaleY * extent;
                        float topX = cosine * width;
                        float sideX = sine * width;
                        float topY = sine * height;
                        float sideY = cosine * height;
                        float middleX = centerX + viewX;
                        float middleY = centerY + viewY;
                        float overX = fabsf(viewX) - fabsf(topX) - fabsf(sideX);
                        float overY = fabsf(viewY) - fabsf(topY) - fabsf(sideY);
                        float cornerX0 = middleX - topX - sideX;
                        float cornerY0 = middleY - topY + sideY;
                        float cornerX1 = middleX - topX + sideX;
                        float cornerY1 = middleY - topY - sideY;
                        float cornerX2 = middleX + topX - sideX;
                        float cornerY2 = middleY + topY + sideY;
                        float cornerX3 = middleX + topX + sideX;
                        float cornerY3 = middleY + topY - sideY;
                        float middleZ = centerZ + viewZ;
                        int x0 = (int)cornerX0;
                        int y0 = (int)cornerY0;
                        int x1 = (int)cornerX1;
                        int y1 = (int)cornerY1;
                        int x2 = (int)cornerX2;
                        int y2 = (int)cornerY2;
                        int x3 = (int)cornerX3;
                        int y3 = (int)cornerY3;
                        int depth = (int)middleZ;

                        if (!(halfWidth < overX) && !(halfHeight < overY)) {
                            depth = Clamp(depth + sprite->depthOffset, 0, 0xFFFFFF);

                            unsigned int color = sprite->color;

                            if (limit - out >= 6) {
                                Vertex *corner;

                                SET_FIRST(out, 0, 0, x0, y0, depth);
                                SET_FIRST(out + 1, 0, color, x0, y0, depth);
                                SET_NEXT(out + 2, uvBottom, color, x1, y1, depth);
                                SET_NEXT(out + 3, uvRight, color, x2, y2, depth);
                                SET_NEXT(out + 4, uvBoth, color, x3, y3, depth);
                                SET_NEXT(out + 5, uvBoth, 0, x3, y3, depth);
                                out += 6;
                            }
                        }
                    }
                } while (0);
            }
            sprite++;
        } while (sprite != end);
        list->count = end - (list->sprites + list->first);
    }
    D_0014B018 = 0;
    return out - vertices;
}
