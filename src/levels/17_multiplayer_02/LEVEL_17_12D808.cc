/* RAC5 role
 * Symbol: func_12D808
 * Name: DrawMuzzleFlash
 * Kind: descriptive
 * Subsystem: Weapons / Shot effects
 * Confidence: medium
 * Behavior: Draws the flash of a shot for one view as three colored quads
 *   around the position of an object. The quads lie in the plane of the given
 *   axes: a wide one in the outer color of the effect preset, one at 60
 *   percent of the size in the second color, turned by the angle in the
 *   object's state, and an opaque white one inside at 90 percent of the
 *   second. It writes 18 vertices into the view's vertex buffer and does
 *   nothing when the buffer has no room for them.
 * Evidence: The preset record in D_001C4880 is the one LEVEL_16_1325D8.c
 *   reads for sparks, smoke and hit flash, and the caller LEVEL_16_132A60.c
 *   runs both in one shot command. The vertex layout and the submit loop over
 *   D_00245450, D_00245458 and func_089F30 are the ones of LEVEL_16_1095F8.cc.
 *   That the effect sits at the muzzle is inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x12D808; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x12D808 */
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
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x1C];
    int preset;
    char pad_20[0x78];
    float angle;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x1C];
    State *state;
} Object;

typedef struct {
    unsigned int outer_color;
    unsigned int middle_color;
    float size;
    char pad_0C[0x1C];
    float spark_size;
    unsigned int spark_color;
    float smoke_size;
    unsigned int smoke_color;
    unsigned int flash_color;
    float flash_size;
    float flash_growth;
    int has_flash;
} Preset;

typedef struct {
    float u;
    float v;
    float q;
    float pad_0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern "C" {
extern struct { unsigned int mask; } D_00197A44;
extern int D_001B0B60;
extern int D_001B0B64;
extern int D_001B0B68;
extern int D_001B8B28[];
extern const Preset D_001C4880[];
extern int D_00245450[2];
extern int D_00245458[2];
extern int D_00245470[2];
extern int D_00245478[2];
extern int D_00245480[2];

extern int func_089F30(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
extern void func_102C98(Matrix *out, const Vec4 *axis, float angle);
extern void func_103B00(Vec3 *out, const Matrix *matrix, const Vec3 *in);
void func_12D808(Object *object, const Matrix *axes, unsigned int view);
}

#define SET_VERTEX(vertex, s, t, color, point) \
    do { \
        Vertex *target = (vertex); \
        target->u = (s); \
        target->v = (t); \
        target->q = 1.0f; \
        target->red = ((color) & 0xFF) * 0.5f; \
        target->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        target->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        target->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        target->x = (point).x; \
        target->y = (point).y; \
        target->z = (point).z; \
        target->w = 1.0f; \
    } while (0)

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void ResetView(unsigned int i)
{
    D_00245470[i] = 0;
    D_00245478[i] = 0;
    D_00245480[i] = -1;
}

static inline bool IsViewActive(unsigned int i)
{
    return D_00197A44.mask & (1 << i);
}

static inline int GetBuffer(unsigned int view)
{
    return D_00245450[view];
}

static inline bool IsFull(unsigned int view, int size)
{
    return D_00245458[view] < size;
}

static inline void DrawVertices(int count, int key)
{
    for (unsigned int i = 0; i < 2; i++) {
        if (IsViewActive(i)) {
            int data = GetBuffer(i);

            ResetView(i);
            int size = count * D_001B8B28[(key & 0x3C) >> 2];
            D_00245450[i] = data + size;
            D_00245458[i] -= size;
            func_089F30(data, count, key, 0, 0, 0, i);
        }
    }
}

void func_12D808(Object *object, const Matrix *axes, unsigned int view)
{
    State *state = object->state;
    unsigned int outer = D_001C4880[state->preset].outer_color | 0xC8000000;
    unsigned int middle = D_001C4880[state->preset].middle_color | 0xFF000000;
    unsigned int inner = 0xFF << 24 | 0xFFFFFF;

    if (IsFull(view, 18 * sizeof(Vertex)))
        return;

    D_00197A44.mask = 1 << view;

    int data = GetBuffer(view);
    Vertex *out = (Vertex *)data;

    Vec3 center;
    Vec3 right;
    Vec3 up;
    Vec3 corner0;
    Vec3 corner1;
    Vec3 corner2;
    Vec3 corner3;

    Copy(&center, &object->position);
    Scale(&right, (const Vec3 *)&axes->right, D_001C4880[state->preset].size);
    Scale(&up, (const Vec3 *)&axes->up, D_001C4880[state->preset].size);
    Add(&corner0, &center, &up);
    Subtract(&corner2, &center, &up);
    Subtract(&corner1, &corner0, &right);
    Subtract(&corner3, &corner2, &right);
    Add(&corner0, &corner0, &right);
    Add(&corner2, &corner2, &right);

    float u0 = 0.0f;
    float u1 = 1.0f;

    SET_VERTEX(&out[0], u0, 0.0f, outer, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, outer, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, outer, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, outer, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, outer, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, outer, corner3);

    out += 6;

    DrawVertices(6, D_001B0B60);

    Vec3 arm0;
    Vec3 arm1;
    Vec3 arm2;
    Vec3 arm3;
    Vec3 turned0;
    Vec3 turned1;
    Vec3 turned2;
    Vec3 turned3;
    Matrix turn;

    Subtract(&arm0, &corner0, &center);
    Subtract(&arm1, &corner1, &center);
    Subtract(&arm2, &corner2, &center);
    Subtract(&arm3, &corner3, &center);
    Scale(&arm0, &arm0, 0.6f);
    Scale(&arm1, &arm1, 0.6f);
    Scale(&arm2, &arm2, 0.6f);
    Scale(&arm3, &arm3, 0.6f);
    func_102C98(&turn, &axes->front, state->angle);
    func_103B00(&turned0, &turn, &arm0);
    func_103B00(&turned1, &turn, &arm1);
    func_103B00(&turned2, &turn, &arm2);
    func_103B00(&turned3, &turn, &arm3);
    Add(&corner0, &center, &turned0);
    Add(&corner1, &center, &turned1);
    Add(&corner2, &center, &turned2);
    Add(&corner3, &center, &turned3);
    SET_VERTEX(&out[0], u0, 0.0f, middle, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, middle, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, middle, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, middle, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, middle, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, middle, corner3);
    out += 6;
    DrawVertices(6, D_001B0B64);

    Scale(&arm0, &arm0, 0.9f);
    Add(&corner0, &center, &arm0);
    Scale(&arm1, &arm1, 0.9f);
    Add(&corner1, &center, &arm1);
    Scale(&arm2, &arm2, 0.9f);
    Add(&corner2, &center, &arm2);
    Scale(&arm3, &arm3, 0.9f);
    Add(&corner3, &center, &arm3);
    SET_VERTEX(&out[0], u0, 0.0f, inner, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, inner, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, inner, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, inner, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, inner, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, inner, corner3);
    DrawVertices(6, D_001B0B68);
}
