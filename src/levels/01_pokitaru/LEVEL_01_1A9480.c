/* RAC5 role
 * Symbol: func_1A9480
 * Name: DrawWaveSurface
 * Kind: descriptive
 * Subsystem: Rendering / Wave surfaces
 * Confidence: medium
 * Behavior: Draws a surface that moves in waves. It copies the vertices to
 *   the scratchpad, moves each one along its normal by a stored height,
 *   changes its color with the height, computes the normals of the triangles
 *   and the vertices again, sends one constant to the vector unit and queues
 *   every strip. The wave size follows the average time of the last five
 *   frames.
 * Evidence: The vertices are written to the scratchpad and drawn by
 *   func_1A9108 with the color table D_003970F0, the object flag selects one
 *   of two height arrays, func_0A0E58 gives the frame time that is kept in
 *   D_003970C0, and D_00226A00 is indexed with the number of triangles around
 *   a vertex. What the surface is in the game is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1A9480; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1A9480 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int word[4];
} Tag;

typedef struct {
    int pad00;
    u128 *next;
    Tag *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct {
    int color;
    Vec3 normal;
    Vec3 position;
} Vertex;

typedef struct {
    unsigned short count;
    unsigned short triangles[7];
} Neighbours;

typedef struct {
    char data[0xF8];
} Material;

typedef struct {
    char pad00[0x10];
    int material;
    char pad14[0x10];
    unsigned int vertex_count;
    char pad28[4];
    Neighbours *neighbours;
    Vertex *vertices;
    unsigned int triangle_count;
    unsigned int *triangles;
    Vec3 *triangle_normals;
    unsigned int strip_count;
    unsigned short *strips;
} Surface;

typedef struct {
    char pad000[0x104];
    unsigned int flags;
    int heights[2][0x1EC];
} State;

typedef struct {
    char pad00[0x47];
    unsigned char frame;
    char pad48[0x10];
    State *state;
} Object;

typedef struct {
    char pad00[4];
    int kind;
    char pad08[4];
    Material *materials;
    char pad10[0xC];
    Surface *surface;
} Request;

#define SCRATCHPAD ((Vertex *)0x70000000)

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern float D_00208C84;
extern float D_00208C88;
extern float D_00208C8C;
extern float D_00208C90;
typedef struct {
    unsigned int index;
} FrameCounter;

extern FrameCounter D_00208C98;
extern float D_00226A00[];
extern Tag D_00226A20;
extern float D_003970C0[5];
extern Tag D_003970F0[];

extern void *memset(void *p, int value, unsigned int size);
extern void dlib_displist_set_blend_state(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const void *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_DirtyAllMatricies(void) __asm__("DirtyAllMatricies__Q34scee3Psp3Gumv");
extern int func_0941B0(Material *material, unsigned int slot, unsigned int frame, int colors);
extern void func_0A0908(int state);
extern void func_0A0A10(void);
extern void func_0A0A90(int a, int b);
extern void func_0A0AA0(float a, float b);
extern void func_0A0AC0(void);
extern void func_0A0B78(float a, float b);
extern void func_0A0BC8(int a, int b, int c, int d, unsigned int e);
extern float func_0A0E58(void);
extern void func_0A1C30(void);
extern void func_0A1FF0(int a, int b, int c);
extern void func_0A2110(int a, int b);
extern void func_0A2468(int a);
extern void func_1A9108(unsigned short count, const unsigned short *indices, const Vertex *vertices, const Tag *colors);

static __inline__ void Subtract(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - b->y * a->z;
    out->y = a->z * b->x - b->z * a->x;
    out->z = a->x * b->y - b->x * a->y;
}

static __inline__ void Scale(Vec3 *out, const Vec4 *in, float s)
{
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static __inline__ void Add(Vec4 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void MoveAlongNormal(Vertex *vertex, float distance)
{
    vertex->position.x += distance * vertex->normal.x * 0.00005f;
    vertex->position.y += distance * vertex->normal.y * 0.00005f;
    vertex->position.z += distance * vertex->normal.z * 0.00005f;
}

static __inline__ void SetNormal(Vertex *vertex, const Vec4 *sum, float s)
{
    vertex->normal.x = sum->x * s;
    vertex->normal.y = sum->y * s;
    vertex->normal.z = sum->z * s;
}

static __inline__ void TriangleNormal(Vec3 *out, const Vertex *a, const Vertex *b, const Vertex *c)
{
    Vec4 first;
    Vec4 second;
    Vec4 normal;

    Subtract(&first, &a->position, &b->position);
    Subtract(&second, &a->position, &c->position);
    Cross(&normal, &first, &second);
    Scale(out, &normal, 33.333336f);
}

static __inline__ void VertexNormal(const Surface *surface, Vertex *vertices, unsigned int index)
{
    Vec4 sum;
    const Neighbours *neighbours;
    int i;

    memset(&sum, 0, sizeof(Vec3));
    neighbours = &surface->neighbours[index];
    for (i = 0; i < neighbours->count; i++) {
        const Vec3 *normal = &surface->triangle_normals[neighbours->triangles[i]];

        Add(&sum, normal);
    }
    SetNormal(&vertices[index], &sum, D_00226A00[neighbours->count]);
}

static __inline__ void Flush(DisplayList *list)
{
    int *next;

    *list->tag = g_cntTag;
    next = (int *)list->next;
    next[0] = 0;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x13000000;
    list->next++;
    *(unsigned short *)list->tag = 1;
    list->tag = (Tag *)list->next;
    list->next++;
}

static __inline__ void Upload(DisplayList *list, const Tag *data)
{
    Tag copy = *data;

    *list->tag = g_cntTag;
    list->next[0] = 0;
    ((int *)list->next)[3] = 0x6C010015;
    list->next[1] = *(u128 *)&copy;
    *(unsigned short *)list->tag = 2;
    list->tag = (Tag *)(list->next + 2);
    list->next += 3;
}

void func_1A9480(Object *object, Request *request)
{
    State *state = object->state;

    if (request->kind == 0x10000006) {
        Surface *surface = request->surface;

        if (surface->vertex_count * sizeof(Vertex) <= 0x4000) {
            int *heights;
            Vertex *vertices;
            float average;
            float scale;
            unsigned int i;
            unsigned int j;
            unsigned int k;
            unsigned int n;
            unsigned short *strip;
            unsigned int *triangles;
            Vec3 *normals;
            DisplayDouble *lists;

            func_0A2110(1, 2);
            heights = state->heights[0];
            func_0A2468(1);
            vertices = SCRATCHPAD;
            lists = &db_dlist;
            dlib_displist_set_blend_state(lists->list, 0x48);
            Gum_MatrixMode(2);
            Gum_LoadMatrix(object);
            Gum_UpdateMatrix();
            func_0A0A90(0, 0);
            func_0A0AA0(D_00208C84, D_00208C88);
            func_0A0B78(D_00208C8C, D_00208C90);
            func_0A0AC0();
            if (!(state->flags & 1))
                heights = state->heights[1];
            func_0941B0(&request->materials[surface->material], 0, object->frame, 1);
            D_003970C0[D_00208C98.index % 5] = func_0A0E58();
            average = (D_003970C0[0] + D_003970C0[1] + D_003970C0[2] + D_003970C0[3] + D_003970C0[4]) / 5.0f;
            scale = 0.35f;
            if (average > 30.0f && average < 33.0f)
                scale = 1.0f - (average - 30.0f) / 3.0f;
            D_00208C98.index++;

            for (i = 0; i < surface->vertex_count; i++) {
                Vertex *vertex = &vertices[i];
                int height;
                float distance;

                *vertex = surface->vertices[i];
                height = heights[i];
                if (height > 0xFB4)
                    height = 0xFB4;
                if (height < -0xFB4)
                    height = -0xFB4;
                distance = (float)height * scale;
                height = height / 32 + 0x80;
                vertex->color = height;
                MoveAlongNormal(vertex, distance);
            }

            triangles = surface->triangles;
            normals = surface->triangle_normals;
            for (j = 0; j < surface->triangle_count; j++) {
                unsigned int word = *triangles++;
                const Vertex *a = &vertices[word & 0x3FF];
                const Vertex *b = &vertices[(word >> 10) & 0x3FF];
                const Vertex *c = &vertices[(word >> 20) & 0x3FF];

                TriangleNormal(normals, a, b, c);
                normals++;
            }

            for (k = 0; k < surface->vertex_count; k++)
                VertexNormal(surface, vertices, k);

            ((void (*)(int mode))func_0A0A10)(1);
            func_0A0908(4);
            func_0A0BC8(0, 2, 10, 0, 0xFFFFFFFF);
            func_0A0908(9);
            Gum_DirtyAllMatricies();
            Gum_UpdateMatrix();
            func_0A1C30();
            func_0A1FF0(0, 0x40, 5);
            Upload(lists->list, &D_00226A20);
            Flush(lists->list);
            strip = surface->strips;
            for (n = 0; n < surface->strip_count; n++) {
                unsigned int count = *strip++;

                func_1A9108(count, strip, vertices, D_003970F0);
                strip += count;
            }
            Flush(lists->list);
        }
    }
}
