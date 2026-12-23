/* RAC5 role
 * Symbol: func_0A4220
 * Name: DrawOrientedRectangle
 * Kind: descriptive
 * Subsystem: Rendering / Immediate draw
 * Confidence: high
 * Behavior: Draws one flat colored rectangle around a point, turned to a
 *   given normal. It aligns and reserves room for six vertices in the draw
 *   buffer of the view, submits them with func_0A0A10, builds an up and a left
 *   direction from the normal with func_1388C0, scales them by the height and
 *   the width, and writes the four corners as a strip that starts and ends
 *   with a colorless vertex.
 * Evidence: The vertex layout, the packed color conversion by 0.5 and the
 *   reserve steps on D_002EB888 and D_002EB890 are those of the exact sibling
 *   at LEVEL_04:0x0A0258. D_0023F334 is tested as a mask of views, of which
 *   only the first is used here. The meaning of the format bits is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0A4220; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0A4220 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 up;
    Vec3 left;
    Vec3 forward;
} Basis;

typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern unsigned int D_0023F334;
extern int D_0025A5F8[];
extern int D_0025A620[];
extern int D_002EB888[];
extern int D_002EB890[];
extern int D_002EB8A8[];
extern int D_002EB8B0[];
extern int D_002EB8B8[];

extern int func_0A0A10(int address, int count, int format, int kind, int first, int second, unsigned int index);
extern void func_1388C0(Vec3 *up, Vec3 *left, const Vec3 *forward);

static __inline__ Vertex *Allocate(int count, int format, int kind, unsigned int index)
{
    int mask = D_0025A620[kind] - 1;
    int start = D_002EB888[index];
    int address = (start + mask) & ~mask;
    int space = D_002EB890[index] - (address - start);
    int size = count * D_0025A5F8[kind];

    if (space < size) {
        address = 0;
    } else {
        D_002EB8A8[index] = 0;
        D_002EB8B0[index] = 0;
        D_002EB8B8[index] = -1;
        D_002EB888[index] = address + size;
        D_002EB890[index] = space - size;
        if (!func_0A0A10(address, count, format, 0, 0, 0, index))
            address = 0;
    }
    return (Vertex *)address;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void LookAlong(Basis *basis, const Vec3 *direction)
{
    func_1388C0(&basis->up, &basis->left, direction);
    Copy(&basis->forward, direction);
}

#define SET_TEXTURE(vertex, s, t) \
    (vertex)->u = (s); \
    (vertex)->v = (t); \
    (vertex)->q = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->r = ((color) & 0xFF) * 0.5f; \
    (vertex)->g = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, left, top, depth) \
    (vertex)->x = (left); \
    (vertex)->y = (top); \
    (vertex)->z = (depth); \
    (vertex)->w = 1.0f

#define SET_VERTEX(vertex, s, t, color, left, top, depth) \
    do { \
        Vertex *corner = (vertex); \
        SET_TEXTURE(corner, s, t); \
        SET_COLOR(corner, color); \
        SET_POSITION(corner, left, top, depth); \
    } while (0)

void func_0A4220(const Vec3 *center, const Vec3 *normal, unsigned int format, unsigned int color, float height, float width)
{
    unsigned int i;
    int kind;

    format = (format & ~0x3C) | 0x18;
    format = (format & ~3) | 1;
    kind = (format >> 2) & 15;
    for (i = 0; i < 1; i++) {
        if (D_0023F334 & (1 << i)) {
            Vertex *vertex = Allocate(6, format, kind, i);
            Basis basis;
            float up_x, up_y, up_z, left_x, left_y, left_z;
            float top_x, top_y, top_z, bottom_x, bottom_y, bottom_z;
            float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;

            if (vertex == 0)
                return;
            LookAlong(&basis, normal);
            up_x = basis.up.x * height;
            up_y = basis.up.y * height;
            up_z = basis.up.z * height;
            bottom_x = center->x - up_x;
            bottom_y = center->y - up_y;
            bottom_z = center->z - up_z;
            top_x = center->x + up_x;
            top_y = center->y + up_y;
            top_z = center->z + up_z;
            left_x = basis.left.x * width;
            left_y = basis.left.y * width;
            left_z = basis.left.z * width;
            x0 = bottom_x - left_x;
            y0 = bottom_y - left_y;
            z0 = bottom_z - left_z;
            x1 = bottom_x + left_x;
            y1 = bottom_y + left_y;
            z1 = bottom_z + left_z;
            x2 = top_x - left_x;
            y2 = top_y - left_y;
            z2 = top_z - left_z;
            x3 = top_x + left_x;
            y3 = top_y + left_y;
            z3 = top_z + left_z;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 108 of 490 words differ */
                float u0 = 0.0f;
                float v0 = 0.0f;

                SET_VERTEX(vertex, u0, v0, 0, x0, y0, z0);
                SET_VERTEX(vertex + 1, u0, v0, color, x0, y0, z0);
                SET_VERTEX(vertex + 2, u0, 1.0f, color, x1, y1, z1);
                SET_VERTEX(vertex + 3, 1.0f, v0, color, x2, y2, z2);
                SET_VERTEX(vertex + 4, 1.0f, 1.0f, color, x3, y3, z3);
                SET_VERTEX(vertex + 5, 1.0f, 1.0f, 0, x3, y3, z3);
            } while (0);
        }
    }
}
