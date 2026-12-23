/* RAC5 role
 * Symbol: func_18D468
 * Name: DrawPlanarMirror
 * Kind: descriptive
 * Subsystem: Rendering / Mirrors
 * Confidence: high
 * Behavior: Draw callback of a flat mirror object. When the viewer is in
 *   front of the mirror plane it mirrors the view point through the plane,
 *   builds an off-center frustum from the four mirror corners and renders the
 *   hero, its attached objects, a list of six objects and the flagged mobys
 *   into the auxiliary render target. The target size depends on the viewer
 *   distance. Afterwards it restores the matrices and the back buffer and
 *   draws the mirror mesh with the rendered picture.
 * Evidence: The matrix is filled as identity minus twice the plane normal
 *   product, the view point passes through it before LookAt, and the frustum
 *   uses the minimum and maximum of the transformed corners. gRT_AuxBuffer
 *   receives width and height from a six-entry size table chosen by the
 *   distance, and func_18D390 draws only objects on the positive side of the
 *   plane. LEVEL_05_18D368 registers the function as a draw callback.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18D468; one complete USA placement
 */

/* LEVEL_05.REL:0x18D468 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    Matrix matrix[4];
} ClipPlanes;

typedef struct {
    unsigned short width;
    unsigned short height;
} Size;

typedef struct {
    Size size[6];
} SizeTable;

typedef struct {
    Vec4 point[4];
} Quad;

typedef struct {
    char pad00[8];
    unsigned short width;
    unsigned short height;
    unsigned short stride;
    char pad0E[2];
    int filter;
} RenderTarget;

typedef struct {
    int word[4];
} Tag;

typedef struct {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct {
    unsigned int area;
    unsigned char special;
} Config;

typedef struct {
    int pad00;
    void *mesh;
    char pad08[0x2C];
} Part;

typedef struct {
    int pad00;
    Part *parts;
} Class;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    Class *type;
    unsigned char part;
    char pad45[0x0F];
    Config *config;
    char pad58[0x0C];
    unsigned int flags;
    char pad68[0x0C];
    unsigned short hidden;
    char pad76[0x0A];
} Moby;

typedef struct {
    char pad000[0x59C];
    char *body;
    char *extra[4];
    char pad5B0[8];
    char *attachment[6];
} Hero;

typedef struct {
    char pad00[0x0C];
    Moby *mobys;
    char pad10[0x20];
    int count;
} Layer;

typedef struct {
    Layer *layer;
    int pad04;
} LayerSlot;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern RenderTarget gRT_AuxBuffer;
extern RenderTarget gRT_BackBuffer;
extern unsigned char D_001E55C8;
extern unsigned char D_001E55C9;
extern unsigned char D_001E5758;
extern unsigned char D_001E5759;
extern int D_001E575C;
extern LayerSlot D_001F790C[1];
extern unsigned char D_001F7910;
extern unsigned char D_001F7911;
extern const Matrix D_00206CC0;
extern const Quad D_00211D20;
extern const SizeTable D_00211D60;
extern Hero D_00220E40;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_LoadGameMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LookAt(const Vec4 *eye, const Vec4 *at, const Vec3 *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void MakeScreenMatrix(Matrix *m, int x, int y, int width, int height, int depth, int a) __asm__("dlib_ms_screen_matrix__FPfiiiiii");
extern void List_Begin(DisplayList *list) __asm__("dlib_displist_direct_begin__FP13DLIB_DISPLIST");
extern void List_Add(DisplayList *list, unsigned long value, unsigned long address) __asm__("dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl");
extern void List_End(DisplayList *list) __asm__("dlib_displist_direct_end__FP13DLIB_DISPLIST");
extern void *memset(void *out, int value, unsigned int size);
extern float ceilf(float x);
extern float sqrtf(float x);

extern Moby *func_0011C8(void);
extern void func_017600(void);
extern void func_017910(unsigned int area);
extern unsigned int func_017920(void);
extern int func_029068(int bit);
extern void func_078A78(ClipPlanes *planes);
extern void func_078CB0(Matrix *model, Matrix *view, Matrix *projection, ClipPlanes *out);
extern void func_080430(Vec4 *out, unsigned int area, Vec4 sphere, int index);
extern void func_081460(Vec4 *plane, Vec4 *sphere, unsigned int area);
extern void func_083448(Moby *moby, void *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_0915A0(int state);
extern void func_09EEC0(int state);
extern void func_09EEE0(int state);
extern void func_09EF80(int mode);
extern void func_09EFC0(unsigned int color);
extern void func_09EFC8(int mode);
extern void func_09EFD8(unsigned int color);
extern void func_09F020(unsigned int color);
extern void func_09F028(int value);
extern void func_09F038(int a, int b);
extern void func_09F040(int a, int b);
extern void func_09F048(int a, int b);
extern void func_09F168(int a, int b, int c);
extern void func_09F170(int a, int b, int c);
extern void func_09F178(int mode);
extern void func_09F188(int a, int b, int c, int d, int e);
extern void func_0A06D0(int enable, int mode);
extern void func_0A0A28(int enable);
extern void func_0A3E18(int value);
extern void func_0A4010(RenderTarget *target, int mode);
extern void func_0A4288(RenderTarget *target, int mode);
extern void func_120DF0(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_121BA8(Vec4 *out, const Matrix *matrix, const Vec4 *point);
extern void func_18D390(char *object, float *plane, float *position, int priority);
extern unsigned int func_1DA670(float value);

static __inline__ Hero *GetHero(void)
{
    return &D_00220E40;
}

#define DOT(a, b) ((a).x * (b).x + (a).y * (b).y + (a).z * (b).z)

#define LENGTH(v) sqrtf(DOT(v, v))

static __inline__ void EndBlock(DisplayList *list)
{
    unsigned int *words;

    *(Tag *)list->tag = g_cntTag;
    words = (unsigned int *)list->next;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0x13000000;
    list->next += 0x10;
    *(unsigned short *)list->tag = 1;
    list->tag = list->next;
    list->next += 0x10;
}

static __inline__ void SetRow(Matrix *out, int row, float x, float y, float z, float w)
{
    out->m[row][0] = x;
    out->m[row][1] = y;
    out->m[row][2] = z;
    out->m[row][3] = w;
}

static __inline__ void MakeReflection(Matrix *out, const Vec4 *plane)
{
    float x = plane->x * -2.0f;
    float y = plane->y * -2.0f;
    float z = plane->z * -2.0f;

    SetRow(out, 0, x * plane->x + 1.0f, y * plane->x + 0.0f, z * plane->x + 0.0f, 0.0f);
    SetRow(out, 1, x * plane->y + 0.0f, y * plane->y + 1.0f, z * plane->y + 0.0f, 0.0f);
    SetRow(out, 2, x * plane->z + 0.0f, y * plane->z + 0.0f, z * plane->z + 1.0f, 0.0f);
    SetRow(out, 3, x * plane->w + 0.0f, y * plane->w + 0.0f, z * plane->w + 0.0f, 1.0f);
}

static __inline__ void MakeFrustum(Matrix *out, float left, float right, float bottom, float top, float near, float far)
{
    SetRow(out, 0, 2.0f * near / (right - left), 0.0f, 0.0f, 0.0f);
    SetRow(out, 1, 0.0f, 2.0f * near / (top - bottom), 0.0f, 0.0f);
    SetRow(out, 2, (left + right) / (right - left), (top + bottom) / (top - bottom), far / (near - far), -1.0f);
    SetRow(out, 3, 0.0f, 0.0f, near * far / (near - far), 0.0f);
}

static __inline__ float Max(float a, float b)
{
    return a < b ? b : a;
}

static __inline__ unsigned long Scissor(unsigned int left, unsigned int right, unsigned int top, unsigned int bottom)
{
    return (unsigned long)left | ((unsigned long)right << 16) | ((unsigned long)top << 32) | ((unsigned long)bottom << 48);
}

void func_18D468(Moby *mirror)
{
    Vec4 plane;
    Vec4 eye;
    Vec3 offset;
    Vec3 up;
    Vec3 right;
    Vec3 guide;
    Matrix reflection;
    Vec4 mirrored;
    Matrix local;
    Matrix moved;
    Matrix view;
    Quad quad;
    Vec4 world[4];
    Vec4 corner[4];
    Vec4 origin;
    Matrix projection;
    Matrix stored;
    SizeTable sizes;
    Matrix screen;
    Matrix through;
    ClipPlanes planes;
    Vec4 sphere;
    Config *config = mirror->config;
    unsigned int area = config->area;
    void *mesh = mirror->type->parts[mirror->part].mesh;
    Hero *hero;
    DisplayList *list;
    Moby *moby;
    Moby *end;
    float distance;
    float left, right_edge, bottom, top;
    float far;
    float length;
    unsigned int level;
    unsigned int steps;
    unsigned int previous;
    unsigned int i;
    unsigned int layer;
    unsigned int index;

    if (mesh == 0)
        return;
    hero = GetHero();
    if (hero == 0)
        return;
    length = LENGTH(mirror->front);
    plane.x = mirror->front.x / length;
    plane.y = mirror->front.y / length;
    plane.z = mirror->front.z / length;
    plane.w = -DOT(plane, mirror->position);
    eye = func_0011C8()->position;
    offset.x = eye.x - mirror->position.x;
    offset.y = eye.y - mirror->position.y;
    offset.z = eye.z - mirror->position.z;
    if (DOT(offset, plane) < 0.0f)
        return;
    length = LENGTH(mirror->up);
    up.x = mirror->up.x / length;
    up.y = mirror->up.y / length;
    up.z = mirror->up.z / length;
    guide = up;
    length = LENGTH(mirror->right);
    right.x = mirror->right.x / length;
    right.y = mirror->right.y / length;
    right.z = mirror->right.z / length;
    MakeReflection(&reflection, &plane);
    local = D_00206CC0;
    local.m[3][0] = eye.x;
    local.m[3][1] = eye.y;
    local.m[3][2] = eye.z;
    func_120DF0(&moved, &local, &reflection);
    mirrored.x = moved.m[3][0];
    mirrored.y = moved.m[3][1];
    mirrored.z = moved.m[3][2];
    mirrored.w = 0.0f;
    distance = (DOT(plane, eye) + plane.w) / LENGTH(plane);
    SetRow(&view, 0, -right.x, -right.y, -right.z, 0.0f);
    SetRow(&view, 1, up.x, up.y, up.z, 0.0f);
    SetRow(&view, 2, plane.x, plane.y, plane.z, 0.0f);
    SetRow(&view, 3, 0.0f, 0.0f, 0.0f, 1.0f);
    quad = D_00211D20;
    for (i = 0; i < 4; i++)
        func_121BA8(&world[i], (Matrix *)mirror, &quad.point[i]);
    func_121BA8(&origin, &view, &mirrored);
    for (i = 0; i < 4; i++) {
        func_121BA8(&corner[i], &view, &world[i]);
        corner[i].x -= origin.x;
        corner[i].y -= origin.y;
        corner[i].z -= origin.z;
    }
    Gum_MatrixMode(0);
    Gum_PushMatrix();
    Gum_MatrixMode(1);
    Gum_PushMatrix();
    far = distance + 60000.0f;
    right_edge = left = corner[0].x;
    top = bottom = corner[0].y;
    for (i = 1; i < 4; i++) {
        if (left < corner[i].x)
            left = corner[i].x;
        if (corner[i].x < right_edge)
            right_edge = corner[i].x;
        if (corner[i].y < bottom)
            bottom = corner[i].y;
        if (top < corner[i].y)
            top = corner[i].y;
    }
    MakeFrustum(&projection, left, right_edge, bottom, top, distance, far);
    Gum_MatrixMode(0);
    Gum_LoadMatrix(&projection);
    Gum_UpdateMatrix();
    Gum_MatrixMode(1);
    Gum_LoadIdentity();
    Gum_LookAt(&mirrored, &eye, &guide);
    Gum_StoreMatrix(&stored);
    Gum_UpdateMatrix();
    func_09EEC0(1);
    func_09F178(6);
    func_09F168(1, 0, 0);
    func_09F170(0, 0, 2);
    func_09EEC0(9);
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09EEC0(1);
    func_09EFD8(0xFFFFFFFF);
    func_09F020(0xFFCFCFCF);
    func_09F028(0);
    sizes = D_00211D60;
    length = Max(LENGTH(offset) - 6.0f, 0.1f);
    steps = func_1DA670(ceilf(length / 5.0f) - 1.0f);
    level = config->special != 0;
    level += steps;
    if (level >= 6)
        level = 5;
    gRT_AuxBuffer.filter = 0;
    gRT_AuxBuffer.width = sizes.size[level].width;
    gRT_AuxBuffer.height = sizes.size[level].height;
    gRT_AuxBuffer.stride = gRT_AuxBuffer.width;
    MakeScreenMatrix(&screen, 0, 0, gRT_AuxBuffer.width, -gRT_AuxBuffer.height, 0xFFFFFF, 0);
    Gum_MatrixMode(4);
    Gum_PushMatrix();
    Gum_LoadGameMatrix(&screen);
    memset(&through, 0, sizeof(through));
    through.m[3][0] = 1792.0f;
    through.m[3][1] = 1840.0f;
    through.m[0][0] = 1.0f;
    through.m[1][1] = 1.0f;
    through.m[2][2] = 1.0f;
    through.m[3][3] = 1.0f;
    Gum_MatrixMode(5);
    Gum_PushMatrix();
    Gum_LoadGameMatrix(&through);
    Gum_UpdateMatrix();
    list = db_dlist.list;
    EndBlock(list);
    List_Begin(list);
    List_Add(list, Scissor(0, gRT_AuxBuffer.width, 0, gRT_AuxBuffer.height), 0x40);
    List_End(list);
    EndBlock(list);
    func_0A4010(&gRT_AuxBuffer, 7);
    EndBlock(list);
    func_0A0A28(1);
    func_078CB0(0, &stored, &projection, &planes);
    func_078A78(&planes);
    D_001E5758 = func_029068(4) ^ 1;
    func_0915A0(D_001E575C);
    previous = func_017920();
    func_017910(area);
    D_001E55C8 = 1;
    D_001E55C9 = 1;
    func_017600();
    func_0A06D0(1, 2);
    func_0A0A28(1);
    D_001E55C8 = 0;
    D_001E55C9 = 0;
    sphere.x = mirror->position.x;
    sphere.y = mirror->position.y;
    sphere.z = mirror->position.z;
    sphere.w = 128.0f;
    func_080430(&sphere, area, sphere, 0);
    func_080430(&sphere, area, sphere, 1);
    func_09EEC0(5);
    func_081460(&plane, &sphere, area);
    func_0A06D0(1, 2);
    func_18D390(hero->body, &plane.x, &mirror->position.x, 0);
    func_18D390(hero->extra[1], &plane.x, &mirror->position.x, -1);
    func_18D390(hero->extra[3], &plane.x, &mirror->position.x, 0);
    func_18D390(hero->extra[0], &plane.x, &mirror->position.x, 0);
    func_18D390(hero->extra[2], &plane.x, &mirror->position.x, -1);
    D_001E5759 = 1;
    for (index = 0; index < 6; index++) {
        if (hero->attachment[index])
            func_18D390(hero->attachment[index], &plane.x, &mirror->position.x, -1);
    }
    D_001E5759 = 0;
    List_Begin(list);
    List_Add(list, 0, 0x3F);
    List_End(list);
    for (layer = 0; layer < 1; layer++) {
        if (D_001F790C[layer].layer == 0)
            continue;
        moby = D_001F790C[layer].layer->mobys;
        if (moby == 0)
            continue;
        end = moby + D_001F790C[layer].layer->count;
        for (; moby != end; moby++) {
            if (moby->flags & 0x200000)
                func_18D390((char *)moby, &plane.x, &mirror->position.x, -1);
        }
    }
    func_017910(previous);
    D_001E5758 = 0;
    func_0915A0(D_001E575C);
    Gum_MatrixMode(1);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    Gum_MatrixMode(0);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    Gum_MatrixMode(4);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    Gum_MatrixMode(5);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
    EndBlock(list);
    func_078A78(0);
    func_0A4010(&gRT_BackBuffer, 0);
    EndBlock(list);
    List_Begin(list);
    List_Add(list, (512L << 16) | (416L << 48), 0x40);
    List_End(list);
    func_0A4288(&gRT_AuxBuffer, 1);
    func_09EEC0(9);
    func_09EFC8(1);
    func_09EFD8(0xFFFFFFFF);
    func_09EEE0(10);
    func_0A06D0(1, 2);
    func_0A0A28(1);
    {
        int special = config->special != 0;

        func_09EEC0(4);
        func_09F188(0, 2, 3, 0, 0);
        func_09EFD8(0xFF);
        func_09EEE0(11);
        func_09EEE0(12);
        func_09EEE0(13);
        func_09EEE0(14);
        func_09EFC0(0xFFFFFFFF);
        func_0A3E18(D_001F7911);
        func_09EEC0(10);
        func_0A0A28(1);
        func_0A06D0(1, 2);
        func_0A0A28(1);
        EndBlock(list);
        func_083448(mirror, mesh, special, ~mirror->hidden, 0, 1, 1);
    }
    if (D_001F7910) {
        func_09EF80(10);
        func_0A3E18(0xFF);
        func_083448(mirror, mesh, 0, ~mirror->hidden, 1, 1, 1);
        func_09EF80(0);
    }
    gRT_AuxBuffer.filter = 2;
    EndBlock(list);
    func_0A0A28(1);
    func_0A06D0(1, 2);
}
