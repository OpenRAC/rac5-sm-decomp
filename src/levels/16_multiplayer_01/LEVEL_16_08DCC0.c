/* RAC5 role
 * Symbol: func_08DCC0
 * Name: DrawSprite
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: high
 * Behavior: Draws one sprite that always faces the camera. It projects the
 *   centre with the matrix of the view, returns when the point is nearer than
 *   the larger side of the sprite or when the sprite is off the screen, takes
 *   aligned room for two vertices from the draw buffer of the view, and queues
 *   them. The two vertices hold opposite corners with their texture position,
 *   the colour at half scale and the depth moved by the bias of the sprite and
 *   limited to 24 bits.
 * Evidence: D_00254150 and D_00254158 are the write cursor and the free
 *   space that AppendMeshVertices (LEVEL_04:0x110FF8) uses, D_00254170,
 *   D_00254178 and D_00254180 describe the last mesh and are reset before
 *   func_0894F0 as in the other callers, and D_001C56A8 and D_001C56D0 are
 *   indexed by the vertex format. The view fields agree with LEVEL_03:0x1FC6D8
 *   and with DRAW_RenderContext in OpenRAC/rac-sac-decomp. No direct caller
 *   was found.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x08DCC0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x08DCC0 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
    int format;
    float width, height;
    unsigned int color;
    int depth_bias;
    unsigned int first_corner;
    unsigned int second_corner;
} Sprite;

typedef struct {
    float m[4][4];
    char pad_40[0x80];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
    char pad_DC[4];
    unsigned int index;
} View;

extern int D_001C56A8[];
extern int D_001C56D0[];
extern int D_00254150[];
extern int D_00254158[];
extern int D_00254170[];
extern int D_00254178[];
extern int D_00254180[];

extern int func_0894F0(int address, int count, int format, int kind, int first, int second, unsigned int index);

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (float)(color & 0xFF) * 0.5f;
    vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ Vertex *Allocate(int count, int format, unsigned int index)
{
    int mask = D_001C56D0[(format >> 2) & 15] - 1;
    int start = D_00254150[index];
    int address = (start + mask) & ~mask;
    int space = D_00254158[index] - (address - start);
    int size = count * D_001C56A8[(format >> 2) & 15];

    if (space < size)
        return 0;
    D_00254180[index] = -1;
    D_00254158[index] = space - size;
    D_00254150[index] = address + size;
    D_00254170[index] = 0;
    D_00254178[index] = 0;
    if (!func_0894F0(address, count, format, 0, 0, 0, index))
        return 0;
    return (Vertex *)address;
}

void func_08DCC0(const View *view, const Sprite *sprite)
{
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float width = sprite->width, height = sprite->height;
    float x = sprite->x, y = sprite->y, z = sprite->z;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
    float half_width, half_height, distance_x, distance_y;
    int left, top, right, bottom, depth;
    Vertex *vertex;

    /* Skips the sprite when it is behind the camera or completely off the screen. */
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 48 bytes shorter */
        clip_x = x * m00 + y * m10 + z * m20 + m30;
        clip_y = x * m01 + y * m11 + z * m21 + m31;
        clip_z = x * m02 + y * m12 + z * m22 + m32;
        clip_w = x * m03 + y * m13 + z * m23 + m33;
        if (clip_w < (width > height ? width : height))
            return;
        inverse = 1.0f / clip_w;
        screen_x = clip_x * inverse;
        screen_y = clip_y * inverse;
        screen_z = clip_z * inverse;
        half_width = scale_x * (width * inverse);
        half_height = scale_y * (height * inverse);
        left = center_x + screen_x - half_width;
        top = center_y + screen_y - half_height;
        right = center_x + screen_x + half_width;
        bottom = center_y + screen_y + half_height;
        depth = center_z + screen_z;
        distance_x = __builtin_fabsf(screen_x) - half_width;
        distance_y = __builtin_fabsf(screen_y) - half_height;
        if (limit_x < distance_x || limit_y < distance_y)
            return;
    } while (0);

    vertex = Allocate(2, sprite->format, view->index);
    if (vertex) {
        int biased = Min(depth + sprite->depth_bias, 0xFFFFFF);
        unsigned int color, first_corner, second_corner;

        if (biased < 0)
            biased = 0;
        color = sprite->color;
        first_corner = sprite->first_corner;
        second_corner = sprite->second_corner;
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 34 of 456 words differ */
            vertex->u = first_corner & 0xFFFF;
            vertex->v = (first_corner >> 16) & 0xFFFF;
            vertex->x = left;
            vertex->y = top;
            vertex->z = biased;
            vertex->w = 1.0f;
            SetColor(vertex, color);
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            Vertex *second = vertex + 1;

            second->u = second_corner & 0xFFFF;
            second->v = (second_corner >> 16) & 0xFFFF;
            second->q = 1.0f;
            SetColor(second, color);
            second->x = right;
            second->y = bottom;
            second->z = biased;
            second->w = 1.0f;
        } while (0);
    }
}
