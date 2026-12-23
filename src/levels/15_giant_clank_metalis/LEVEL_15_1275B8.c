/* RAC5 role
 * Symbol: func_1275B8
 * Name: DrawEffectSprite
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: medium
 * Behavior: Draws one sprite for the effect slot given by the index. The
 *   sprite is centered on the point stored in D_0015D3F8 and its half width
 *   and half height grow by the product of the slot's growth value in
 *   D_002F2D20 and the shape's size. It reserves two vertices, fills them with
 *   opposite corners, the texture extent and the slot color, and draws nothing
 *   when the product is not positive or no vertex space is left.
 * Evidence: The vertex space is taken from the write position D_001B4648 and
 *   the remaining size D_001B4650, and func_07C908 starts a draw of kind 2
 *   with two vertices. func_07D2E8 returns the width and height of the texture
 *   in D_001AFE94. The effect itself is not identified by name.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1275B8, LEVEL_21.REL + 0x1275B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1275B8 */
typedef struct {
    float s, t, q, pad;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad_00[0x34];
    float growth;
    char pad_38[4];
} Effect;

typedef struct {
    char pad_00[0x64];
    float size;
    int center_x;
    int center_y;
    int width;
    int height;
    unsigned int color;
} Shape;

extern int D_001AFE94;
extern int D_00165120[];
extern int D_001650F8[];
extern int D_001B4648;
extern int D_001B4650;
extern int D_001B4668;
extern int D_001B4670;
extern int D_001B4678;
extern Shape D_0015D3F8[];
extern Effect D_002F2D20[];

extern int func_07C908(int a, int b, int c, int d, int e, int f, unsigned int g);
extern void func_07D2E8(int *width, int *height, int texture);

static inline Vertex *Allocate(int count, int format)
{
    int mask = D_00165120[(format >> 2) & 1] - 1;
    int size = count * D_001650F8[(format >> 2) & 1];
    int cursor = D_001B4648;
    int start = (cursor + mask) & ~mask;
    int left = D_001B4650 - (start - cursor);

    if (left < size)
        return 0;
    D_001B4668 = 0;
    D_001B4670 = 0;
    D_001B4678 = -1;
    D_001B4650 = left - size;
    D_001B4648 = start + size;
    return func_07C908(start, count, format, 0, 0, 0, 0) ? (Vertex *)start : 0;
}

static inline unsigned int GetExtent(int texture)
{
    int width;
    int height;

    func_07D2E8(&width, &height, texture);
    return width | (height << 16);
}

static inline void SetPosition(Vertex *v, int x, int y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static inline void SetColor(Vertex *v, unsigned int color)
{
    v->r = (color & 0xFF) * 0.5f;
    v->g = ((color & 0xFF00) >> 8) * 0.5f;
    v->b = ((color & 0xFF0000) >> 16) * 0.5f;
    v->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

void func_1275B8(int index)
{
    Effect *effect = &D_002F2D20[index];
    Shape *shape = &D_0015D3F8[index];
    int size = effect->growth * shape->size;

    if (size > 0) {
        int texture = D_001AFE94;
        int left = shape->center_x - (shape->width + size);
        int top = shape->center_y - (shape->height + size);
        int right = shape->center_x + (shape->width + size);
        int bottom = shape->center_y + (shape->height + size);
        Vertex *v = Allocate(2, (texture << 16) | 0xA0001084);

        if (v) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 11 of 328 words differ */
                unsigned int extent = GetExtent(texture);
                unsigned int color = shape->color;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 44 of 328 words differ */
                    v->s = 0.0f;
                    v->t = 0.0f;
                    SetPosition(v, left, top, 16777215.0f);
                    SetColor(v, color);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 11 of 328 words differ */
                    Vertex *w = v + 1;

                    w->s = extent & 0xFFFF;
                    w->t = (extent >> 16) & 0xFFFF;
                    w->q = 1.0f;
                    SetColor(w, color);
                    SetPosition(w, right, bottom, 16777215.0f);
                } while (0);
            } while (0);
        }
    }
}
