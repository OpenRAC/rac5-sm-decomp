/* RAC5 role
 * Symbol: func_160858
 * Name: InitHealthCratePanes
 * Kind: descriptive
 * Subsystem: Crates / Health crate
 * Confidence: medium
 * Behavior: Static initializer. When called with a nonzero first argument
 *   and the priority 0xFFFF it sets one point to (0, 0, 0, 1), builds 24
 *   vertex records with texture coordinates, one shared color and a position,
 *   which form the four upright sides of a box 0.8 wide between the heights
 *   0.117 and 0.883, and copies them in groups of three into a table of eight
 *   triangles.
 * Evidence: The only caller passes 1 and 0xFFFF, the usual form of a
 *   generated file initializer, and the same body comes out of file-scope
 *   definitions of D_00394E28 and D_003952A8. It lies between the methods of
 *   the CrateHealth class; LEVEL_01:0x160558 copies the triangle table. That
 *   the box is the see-through pane of the crate is inferred from the size and
 *   the low alpha of the color D_0021F9E8.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x160858; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x160858 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 uv;
    Vec4 color;
    Vec4 position;
} Vertex;

typedef struct {
    Vertex corner[3];
} Triangle;

extern const Vec4 D_0021F9E8;
extern Vec4 D_00394E18;
extern Vertex D_00394E28[24];
extern Triangle D_003952A8[8];

extern void *memset(void *out, int value, unsigned int size);

static __inline__ void SetTriangle(Triangle *triangle, const Vertex *corners)
{
    memset(triangle, 0, sizeof(*triangle));
    triangle->corner[0] = corners[0];
    triangle->corner[1] = corners[1];
    triangle->corner[2] = corners[2];
}

#define SET_CORNER(px, py, pz) \
    vertex->color = D_0021F9E8; \
    vertex->position.x = px; \
    vertex->position.y = py; \
    vertex->position.z = pz; \
    vertex->position.w = 1.0f; \
    vertex++;

#define COPY_TRIANGLE(first) \
    SetTriangle(&copy, &D_00394E28[first]); \
    *triangle++ = copy;

void func_160858(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        Vertex *vertex;
        Triangle *triangle;
        Triangle copy;

        D_00394E18.x = 0.0f;
        D_00394E18.y = 0.0f;
        D_00394E18.z = 0.0f;
        D_00394E18.w = 1.0f;

        vertex = D_00394E28;
        memset(vertex, 0, sizeof(*vertex));
        SET_CORNER(-0.402f, 0.117f, 0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(-0.402f, 0.883f, 0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(0.406f, 0.117f, 0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(-0.402f, 0.883f, 0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(0.406f, 0.117f, 0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        vertex->uv.y = 1.0f;
        SET_CORNER(0.406f, 0.883f, 0.5f)

        memset(vertex, 0, sizeof(*vertex));
        SET_CORNER(0.5f, 0.117f, 0.403f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(0.5f, 0.883f, 0.403f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(0.5f, 0.117f, -0.402f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(0.5f, 0.883f, 0.403f)

        memset(vertex, 0, sizeof(*vertex));
        SET_CORNER(0.5f, 0.117f, -0.402f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        vertex->uv.y = 1.0f;
        SET_CORNER(0.5f, 0.883f, -0.402f)

        memset(vertex, 0, sizeof(*vertex));
        SET_CORNER(0.406f, 0.117f, -0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(0.406f, 0.883f, -0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(-0.403f, 0.117f, -0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(0.406f, 0.883f, -0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(-0.403f, 0.117f, -0.5f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        vertex->uv.y = 1.0f;
        SET_CORNER(-0.403f, 0.883f, -0.5f)

        memset(vertex, 0, sizeof(*vertex));
        SET_CORNER(-0.5f, 0.117f, -0.403f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(-0.5f, 0.883f, -0.403f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(-0.5f, 0.117f, 0.402f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.y = 1.0f;
        SET_CORNER(-0.5f, 0.883f, -0.403f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        SET_CORNER(-0.5f, 0.117f, 0.402f)

        memset(vertex, 0, sizeof(*vertex));
        vertex->uv.x = 1.0f;
        vertex->uv.y = 1.0f;
        SET_CORNER(-0.5f, 0.883f, 0.402f)

        triangle = D_003952A8;
        COPY_TRIANGLE(0)
        COPY_TRIANGLE(3)
        COPY_TRIANGLE(6)
        COPY_TRIANGLE(9)
        COPY_TRIANGLE(12)
        COPY_TRIANGLE(15)
        COPY_TRIANGLE(18)
        COPY_TRIANGLE(21)
    }
}
