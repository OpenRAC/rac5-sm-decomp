/* RAC5 role
 * Symbol: func_1D75F0
 * Name: DrawRadarDots
 * Kind: descriptive
 * Subsystem: HUD / Radar
 * Confidence: high
 * Behavior: Draws a six pixel square for each tracked object that has the
 *   radar flag and lies within twenty units of the owner on the ground plane.
 *   The position is turned into the space of the owner and scaled to the size
 *   of the given screen rectangle; the horizontal axis is mirrored when option
 *   4 is on. Does nothing without an owner.
 * Evidence: func_0AD890, func_0AD8C0, func_0AD8F0 and func_0AD9A8 read the
 *   edges and size of a rectangle, func_1322E0 transforms the object position
 *   by the owner matrix, func_1D74E0 picks a colour by class key and
 *   func_0B2770 draws the rectangle. The meaning of option 4 is inferred from
 *   the sign change.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D75F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D75F0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad_00[0x40];
    unsigned int flags;
} Traits;

typedef struct {
    char pad_00[0x10];
    Traits *traits;
} Class;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
    Class *class_40;
} Object;

typedef struct {
    Object *object;
    int pad_04;
} Track;

typedef struct {
    Object *object;
} Owner;

typedef struct {
    Track tracks[8];
    Owner *owner;
    unsigned char count;
} State;

typedef struct {
    char pad_00[0x58];
    State *state;
} Radar;

extern void func_132B08(Matrix *out, Object *object, int part);
extern int func_0AD890(Rect *rect);
extern int func_0AD8C0(Rect *rect);
extern int func_0AD8F0(Rect *rect);
extern int func_0AD9A8(Rect *rect);
extern int func_029E98(unsigned int bit);
extern void func_1322E0(Vec4 *out, Matrix *matrix, Vec4 *in);
extern void *memset(void *p, int c, unsigned int n);
extern unsigned int func_1D74E0(Object *object);
extern void func_0B2770(int label, Rect *rect, unsigned int color);

static __inline__ void GetMatrix(Matrix *out, Object *object)
{
    func_132B08(out, object, 0);
    out->right.w = 0.0f;
    out->up.w = 0.0f;
    out->forward.w = 0.0f;
    out->position.w = 1.0f;
}

static __inline__ float DistanceSquaredXZ(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void func_1D75F0(Radar *radar, Rect *area)
{
    State *state = radar->state;

    if (state->owner != 0) {
        Object *owner = state->owner->object;
        Vec4 *center = &owner->position;
        Matrix matrix;
        Vec4 local;
        Rect dot;
        float sign;
        float half_x;
        float half_y;
        float scale_x;
        float scale_y;
        int x0;
        int y0;
        unsigned int i;

        GetMatrix(&matrix, owner);
        x0 = func_0AD890(area);
        y0 = func_0AD8C0(area);
        sign = 1.0f;
        half_x = (float)func_0AD8F0(area) * 0.5f - 3.0f;
        half_y = (float)func_0AD9A8(area) * 0.5f - 3.0f;
        scale_x = half_x / 20.0f;
        scale_y = half_y / 20.0f;
        if (func_029E98(4))
            sign = -1.0f;
        for (i = 0; i < state->count; i++) {
            Object *object = state->tracks[i].object;
            Rect *rect;
            int x;
            int y;

            if (!(object->class_40->traits->flags & 2))
                continue;
            if (DistanceSquaredXZ(&object->position, center) > 400.0f)
                continue;
            func_1322E0(&local, &matrix, &object->position);
            x = (int)(-local.x * scale_x * sign) + x0;
            y = (int)(-local.z * scale_y) + y0;
            rect = &dot;
            memset(rect, 0, sizeof(Rect));
            dot.left = x - 3;
            dot.top = y - 3;
            dot.right = x + 3;
            dot.bottom = y + 3;
            func_0B2770(0x53, rect, func_1D74E0(object));
        }
    }
}
