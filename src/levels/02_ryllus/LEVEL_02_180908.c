/* RAC5 role
 * Symbol: func_180908
 * Name: DrawStackLevel
 * Kind: descriptive
 * Subsystem: Effects / Stacked glow
 * Confidence: medium
 * Behavior: Draws one level of a stacked effect. It puts a quad at the given
 *   horizontal position and at the base height plus index times the step of
 *   the object, builds its three axes from shared unit vectors and the sizes
 *   of the object shape, shifts the texture by a random amount and submits it
 *   for each enabled view with the given opacity in the top byte of a white
 *   color.
 * Evidence: The caller LEVEL_02_180748 draws two neighboring levels with
 *   complementary opacities. func_09F040 queues a primitive for one view; the
 *   three counters per view at D_002B3B28, D_002B3B30 and D_002B3B38 are reset
 *   first. The class of the object is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x180908; one complete USA placement
 */

/* LEVEL_02.REL:0x180908 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v;
} Uv;

typedef struct {
    Vec3 up;
    Vec3 forward;
    Vec3 right;
    Vec3 pos;
} Frame;

typedef struct {
    int kind;
    Frame *frame;
    Uv offset;
    Uv scale;
    unsigned int color;
} Quad;

typedef struct {
    char pad_00[0xC];
    float height_0C;
    float width_10;
} Shape;

typedef struct {
    float step_00;
} Stack;

typedef struct {
    char pad_00[0x54];
    Shape *shape_54;
    Stack *stack_58;
} Obj;

extern Vec3 D_0022CE08;
extern Vec3 D_0022CE18;
extern Vec3 D_0022CE28;
extern Uv D_00237C38;
extern unsigned int D_0020B434;
extern int D_0021C924;
extern int D_003ADBD8;
extern int D_002B3B28[];
extern int D_002B3B30[];
extern int D_002B3B38[];

extern void *memset(void *p, int value, int size);
extern int rand(void);
extern int func_09F040(int texture, int flags, int state, int d, int e, Quad *quad, unsigned int view);

static __inline__ void Scale(Vec3 *d, float s, const Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ void RandomOffset(Uv *out)
{
    Uv r;

    memset(&r, 0, sizeof(r));
    r.u = (float)rand() * 4.656613e-10f;
    *out = r;
}

static __inline__ void Submit(int texture, int flags, int state, Quad *quad)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0020B434 & (1 << view)) {
            D_002B3B28[view] = 0;
            D_002B3B30[view] = 0;
            D_002B3B38[view] = -1;
            func_09F040(texture, flags, state, 0, 0, quad, view);
        }
    }
}

static __inline__ void DrawQuad(Frame *frame, const Uv *offset, unsigned int color)
{
    Quad quad;

    D_0020B434 = 0xFFFFFFFF;
    quad.kind = 0xF;
    quad.frame = frame;
    quad.offset = *offset;
    quad.scale = D_00237C38;
    quad.color = color;
    Submit(D_0021C924, 0x42, D_003ADBD8, &quad);
}

void func_180908(Obj *obj, Vec3 *pos, float y, float alpha, int index)
{
    Frame frame;
    Uv offset;
    Uv jitter;
    Stack *stack = obj->stack_58;
    Shape *shape = obj->shape_54;

    frame.pos.x = pos->x;
    frame.pos.z = pos->z;
    frame.pos.y = y + index * stack->step_00;
    Scale(&frame.right, shape->width_10, &D_0022CE08);
    Scale(&frame.up, shape->height_0C, &D_0022CE28);
    Scale(&frame.forward, shape->height_0C, &D_0022CE18);
    RandomOffset(&jitter);
    offset = jitter;
    DrawQuad(&frame, &offset, ((int)(alpha * 127.0f) << 24) | 0xFFFFFF);
}
