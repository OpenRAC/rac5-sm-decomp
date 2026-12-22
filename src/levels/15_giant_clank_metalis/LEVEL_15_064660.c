/* RAC5 role
 * Symbol: func_064660
 * Name: DrawGroundSprite
 * Kind: descriptive
 * Subsystem: Rendering / Sprites
 * Confidence: medium
 * Behavior: Draws one square sprite centred on a point in the plane across a
 *   given direction. It builds two axes from the direction and a fixed guide
 *   vector, computes four textured corners at the given size, sets the
 *   texture, blend and depth states, queues one constant and the quad in one
 *   colour, and then restores the states it changed. The integer parameter is
 *   not read.
 * Evidence: Two cross products with D_00164290 give the axes, func_082F28
 *   queues the textured quad, and dlib_displist_set_blend_state and
 *   dlib_displist_set_tex_clamp set the list state; the caller passes a point,
 *   its normal, a small number and a size. That the sprite is a shadow or mark
 *   on the ground is likely from the caller but not proved.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x064660, LEVEL_21.REL + 0x064660; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x064660 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec2 coord;
    Vec3 position;
} Vertex;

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

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern Vec4 D_0014AE40;
extern Vec4 D_0014AE50;
extern struct {
    unsigned int color;
} D_0014AE60;
extern Vec3 D_00164290;

extern void List_SetBlend(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void List_SetClamp(DisplayList *list, int u, int v) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern void func_081270(int state);
extern void func_081330(int mode);
extern void func_081400(float x, float y);
extern void func_081420(void);
extern void func_0814D8(float x, float y);
extern void func_081520(int enabled);
extern void func_081528(int a, int b, int c, int d, unsigned int e);
extern void func_082A08(int enable, int mode);
extern void func_082D60(int enable);
extern void func_082E50(int enable);
extern void func_082F28(const Vec3 *vertex0, const Vec2 *coord0, const Vec3 *vertex1, const Vec2 *coord1, const Vec3 *vertex3,
                        const Vec2 *coord3, const Vec3 *vertex2, const Vec2 *coord2, unsigned int color);

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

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

static __inline__ void SendVector(DisplayList *list, unsigned int command, Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

void func_064660(const Vec3 *center, const Vec3 *direction, int texture, float size)
{
    Vertex vertices[4];
    Vec3 guide;
    Vec3 right;
    Vec3 up;
    float sine;
    float cosine;
    float across;
    float along;

    func_082A08(1, 2);
    func_082D60(0);
    func_082E50(0);
    guide = D_00164290;
    Cross(&right, direction, &guide);
    Cross(&up, direction, &right);
    sine = size * 0.0f;
    cosine = size * 1.0f;
    across = -cosine - sine;
    along = -sine + cosine;
    vertices[0].position.x = across * right.x + along * up.x + center->x;
    vertices[0].position.y = across * right.y + along * up.y + center->y;
    vertices[0].position.z = across * right.z + along * up.z + center->z;
    vertices[0].coord.y = 1.0f;
    vertices[0].coord.x = 1.0f;
    across = -cosine + sine;
    along = -sine - cosine;
    vertices[1].position.x = across * right.x + along * up.x + center->x;
    vertices[1].position.y = across * right.y + along * up.y + center->y;
    vertices[1].position.z = across * right.z + along * up.z + center->z;
    vertices[1].coord.y = 0.0f;
    vertices[1].coord.x = 1.0f;
    across = cosine - sine;
    along = sine + cosine;
    vertices[3].position.x = across * right.x + along * up.x + center->x;
    vertices[3].position.y = across * right.y + along * up.y + center->y;
    vertices[3].position.z = across * right.z + along * up.z + center->z;
    vertices[3].coord.y = 1.0f;
    vertices[3].coord.x = 0.0f;
    across = cosine + sine;
    along = sine - cosine;
    vertices[2].position.x = across * right.x + along * up.x + center->x;
    vertices[2].position.y = across * right.y + along * up.y + center->y;
    vertices[2].position.z = across * right.z + along * up.z + center->z;
    vertices[2].coord.y = 0.0f;
    vertices[2].coord.x = 0.0f;
    func_0814D8(0.0f, 0.0f);
    func_081400(1.0f, 1.0f);
    func_081420();
    func_081270(1);
    func_081330(10);
    func_081520(1);
    func_081270(4);
    func_081270(9);
    func_081528(0, 10, 1, 0, 0xFFFFFFFF);
    List_SetBlend(db_dlist.list, 0x8000000081UL);
    List_SetBlend(db_dlist.list, 0x8000000062UL);
    List_SetClamp(db_dlist.list, 0, 0);
    SendVector(db_dlist.list, 0x6C010015, &D_0014AE40);
    EndBlock(db_dlist.list);
    func_082F28(&vertices[0].position, &vertices[0].coord, &vertices[1].position, &vertices[1].coord, &vertices[2].position,
                &vertices[2].coord, &vertices[3].position, &vertices[3].coord, D_0014AE60.color);
    EndBlock(db_dlist.list);
    List_SetBlend(db_dlist.list, 0x44UL);
    SendVector(db_dlist.list, 0x6C010015, &D_0014AE50);
    func_081400(1.0f, 1.0f);
    func_081330(0);
    func_081520(0);
    func_082D60(1);
}
