/* RAC5 role
 * Symbol: func_074A58
 * Name: DrawLayeredBillboard
 * Kind: descriptive
 * Subsystem: Effects / Billboard
 * Confidence: high
 * Behavior: Draws an animated billboard of four layers. It takes the
 *   position of the given matrix plus an offset, builds an orthogonal frame
 *   whose third axis points away from the camera, and stretches the frame
 *   along the three axes of the matrix by the given size, which grows with the
 *   animation amount. Each layer is then submitted with its scroll, its scale,
 *   its texture and its color with the given alpha, once for every enabled
 *   view.
 * Evidence: func_0011C8 returns the camera matrix, func_11D4F0 builds the
 *   two other axes of the frame and func_11F578 scales a 4x3 matrix along an
 *   axis. D_001E5374 is a mask of enabled views, and D_002893A8, D_002893B0
 *   and D_002893B8 are reset for the view before func_091680 submits the
 *   vertices. When the camera is at the same point, its own third axis is
 *   used.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x074A58; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x074A58 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
} Matrix;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    unsigned int color;
    char pad_04[0xC];
    int texture;
    Vec2 scale;
} Layer;

typedef struct {
    char pad_00[0x18];
    float growth;
    Layer layers[4];
} Style;

typedef struct {
    const Style *style;
    void *vertices;
    int count;
} Billboard;

typedef struct {
    float amount;
    float field_04;
    Vec2 scroll[4];
} Animation;

typedef struct {
    int mode;
    Frame *frame;
    Vec2 scroll;
    Vec2 scale;
    unsigned int color;
} Draw;

extern unsigned int D_001E5374;
extern int D_002893A8[], D_002893B0[], D_002893B8[];

extern Matrix *func_0011C8(void);
extern void func_11D4F0(Vec3 *right, Vec3 *up, const Vec3 *forward, const Vec3 *world_up, const Vec3 *world_right);
extern void func_11F578(Frame *out, Frame *in, int unused, const Vec3 *axis, float factor);
extern void func_091680(void *vertices, int count, int texture, int a, int b, Draw *draw, unsigned int view);
extern float sqrtf(float x);

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalise(Vec3 *out, const Vec3 *in, const Vec3 *fallback)
{
    float square = Dot(in, in);

    if (square < 0x1p-22f) {
        Copy(out, fallback);
    } else {
        float length = sqrtf(square);
        float inv = 1.0f / length;

        Scale(out, in, inv);
    }
}

static __inline__ void Orient(Frame *frame, const Vec3 *forward, const Matrix *camera)
{
    func_11D4F0(&frame->right, &frame->up, forward, &camera->up, &camera->right);
    Copy(&frame->forward, forward);
}

static __inline__ void Submit(void *vertices, int count, int texture, Draw *draw)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E5374 & (1 << view)) {
            D_002893A8[view] = 0;
            D_002893B0[view] = 0;
            D_002893B8[view] = -1;
            func_091680(vertices, count, texture, 0, 0, draw, view);
        }
    }
}

static __inline__ void DrawLayer(void *vertices, int count, int texture, Frame *frame, const Vec2 *scroll, const Vec2 *scale, unsigned int color)
{
    Draw draw;

    draw.mode = 15;
    draw.frame = frame;
    draw.scroll = *scroll;
    draw.scale = *scale;
    draw.color = color;
    Submit(vertices, count, texture, &draw);
}

void func_074A58(const Animation *animation, const Billboard *billboard, const Matrix *matrix, const Vec3 *offset, const Vec3 *size, unsigned int alpha)
{
    const Style *style = billboard->style;
    const Matrix *camera = func_0011C8();
    Vec3 delta;
    Vec3 position;
    Vec3 forward;
    Frame frame;
    float growth;
    unsigned int i;

    Add(&position, &matrix->position, offset);
    Subtract(&delta, &position, &camera->position);
    Normalise(&forward, &delta, &camera->forward);
    Negate(&forward);
    Orient(&frame, &forward, camera);
    Set(&frame.position, 0.0f, 0.0f, 0.0f);
    growth = style->growth * animation->amount + 1.0f;
    func_11F578(&frame, &frame, 0, &matrix->right, size->x * growth);
    func_11F578(&frame, &frame, 0, &matrix->up, size->y * growth);
    func_11F578(&frame, &frame, 0, &matrix->forward, size->z * growth);
    frame.position = position;
    for (i = 0; i < 4; i++) {
        const Layer *layer = &style->layers[i];

        DrawLayer(billboard->vertices, billboard->count, layer->texture, &frame, &animation->scroll[i], &layer->scale, WithAlpha(layer->color, alpha));
    }
}
