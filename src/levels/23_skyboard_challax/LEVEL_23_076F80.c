/* RAC5 role
 * Symbol: func_076F80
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
 * Evidence: Two cross products with D_001E2C90 give the axes, func_099370
 *   queues the textured quad, and dlib_displist_set_blend_state and
 *   dlib_displist_set_tex_clamp set the list state; the caller passes a point,
 *   its normal, a small number and a size. That the sprite is a shadow or mark
 *   on the ground is likely from the caller but not proved.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x076F80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x076F80 */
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
extern Vec4 D_001C95C0;
extern Vec4 D_001C95D0;
extern struct {
    unsigned int color;
} D_001C95E0;
extern Vec3 D_001E2C90;

extern void List_SetBlend(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void List_SetClamp(DisplayList *list, int u, int v) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern void func_097650(int state);
extern void func_097710(int mode);
extern void func_0977E0(float x, float y);
extern void func_097800(void);
extern void func_0978B8(float x, float y);
extern void func_097900(int enabled);
extern void func_097908(int a, int b, int c, int d, unsigned int e);
extern void func_098E50(int enable, int mode);
extern void func_0991A8(int enable);
extern void func_099298(int enable);
extern void func_099370(const Vec3 *vertex0, const Vec2 *coord0, const Vec3 *vertex1, const Vec2 *coord1, const Vec3 *vertex3,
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

void func_076F80(const Vec3 *center, const Vec3 *direction, int texture, float size)
{
    Vertex vertices[4];
    Vec3 guide;
    Vec3 right;
    Vec3 up;
    float sine;
    float cosine;
    float across;
    float along;

    func_098E50(1, 2);
    func_0991A8(0);
    func_099298(0);
    guide = D_001E2C90;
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
    func_0978B8(0.0f, 0.0f);
    func_0977E0(1.0f, 1.0f);
    func_097800();
    func_097650(1);
    func_097710(10);
    func_097900(1);
    func_097650(4);
    func_097650(9);
    func_097908(0, 10, 1, 0, 0xFFFFFFFF);
    List_SetBlend(db_dlist.list, 0x8000000081UL);
    List_SetBlend(db_dlist.list, 0x8000000062UL);
    List_SetClamp(db_dlist.list, 0, 0);
    SendVector(db_dlist.list, 0x6C010015, &D_001C95C0);
    EndBlock(db_dlist.list);
    func_099370(&vertices[0].position, &vertices[0].coord, &vertices[1].position, &vertices[1].coord, &vertices[2].position,
                &vertices[2].coord, &vertices[3].position, &vertices[3].coord, D_001C95E0.color);
    EndBlock(db_dlist.list);
    List_SetBlend(db_dlist.list, 0x44UL);
    SendVector(db_dlist.list, 0x6C010015, &D_001C95D0);
    func_0977E0(1.0f, 1.0f);
    func_097710(0);
    func_097900(0);
    func_0991A8(1);
}
