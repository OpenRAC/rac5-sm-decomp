/* RAC5 role
 * Symbol: func_08C960
 * Name: UploadLightBlock
 * Kind: descriptive
 * Subsystem: Renderer / Lighting
 * Confidence: high
 * Behavior: Builds two matrices from the global light records and appends
 *   them to the current display list: three quadwords of light directions at
 *   address 0x15 and four quadwords of light colours with a constant material
 *   row at address 0x18. It then appends a vector (0, 0, 0, 1) at 0x1C and a
 *   constant vector at 0x1D, and resets the two colour words D_001F63D0 and
 *   D_001F63D4. Returns nothing.
 * Evidence: D_001F6308 and D_001F6318 fill the first two columns of the
 *   direction matrix, D_001F6328 and D_001F6338 the first two rows of the
 *   colour matrix, both started from the identity matrix D_00217DC0. The
 *   transfers use g_cntTag and the list held by db_dlist. The meaning of the
 *   last constant vector D_0020FFE0 is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x08C960; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x08C960 */
typedef unsigned int Quad __attribute__((mode(TI)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct {
    unsigned int word[4];
} Tag;

typedef struct {
    int size;
    char *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

extern Matrix D_00217DC0;
extern Vec4 D_001F6308;
extern Vec4 D_001F6318;
extern Vec4 D_001F6328;
extern Vec4 D_001F6338;
extern unsigned int D_001F63D0;
extern unsigned int D_001F63D4;
extern Vec3 D_0020FFC0;
extern Vec3 D_0020FFD0;
extern Vec4 D_0020FFE0;
extern DisplayDouble db_dlist;
extern Tag g_cntTag;

extern void *memset(void *dest, int value, int size);
extern void List_AddQuads(DisplayList *list, int address, const void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");

static __inline__ void Set3(Vec4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy3(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddQuad(DisplayList *list, int address, const Vec4 *data)
{
    *(Tag *)list->tag = g_cntTag;
    *(Quad *)list->next = 0;
    ((unsigned int *)list->next)[3] = 0x6C010000 | address;
    ((Quad *)list->next)[1] = *(const Quad *)data;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static __inline__ void SetColumns(Matrix *m, const Vec4 *a, const Vec4 *b)
{
    m->x.x = a->x;
    m->y.x = a->y;
    m->z.x = a->z;
    m->x.y = b->x;
    m->y.y = b->y;
    m->z.y = b->z;
    m->x.z = 0.0f;
    m->y.z = 0.0f;
    m->z.z = 0.0f;
}

void func_08C960(void)
{
    Matrix directions = D_00217DC0;
    Matrix colors = D_00217DC0;
    Vec3 first = D_0020FFC0;
    Vec3 second = D_0020FFD0;
    Vec4 ambient;
    Vec4 factor;
    DisplayList *list;

    SetColumns(&directions, &D_001F6308, &D_001F6318);
    Copy3(&colors.x, &D_001F6328);
    Copy3(&colors.y, &D_001F6338);
    Set3(&colors.z, 0.0f, 0.0f, 0.0f);
    colors.w.x = 32.0f;
    colors.w.y = 40.0f;
    colors.w.z = 40.0f;
    colors.w.w = 128.0f;
    D_001F63D0 = 0xFFFF0000;
    D_001F63D4 = 0xFFFFFFFF;
    memset(&ambient, 0, 16);
    ambient.w = 1.0f;
    factor = D_0020FFE0;
    list = db_dlist.list;
    List_AddQuads(list, 0x15, &directions, 3);
    List_AddQuads(list, 0x18, &colors, 4);
    AddQuad(list, 0x1C, &ambient);
    AddQuad(list, 0x1D, &factor);
}
