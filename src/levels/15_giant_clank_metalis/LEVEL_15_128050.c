/* RAC5 role
 * Symbol: func_128050
 * Name: DrawElementGroups
 * Kind: descriptive
 * Subsystem: Effects / Rendering
 * Confidence: medium
 * Behavior: Draws every element of a chain of groups. For each element it
 *   takes the direction from the camera position to the element (or the camera
 *   forward axis when they coincide), moves the element by half its size along
 *   that direction, reserves output space and writes a two-point primitive
 *   with the material selected by the settings, its scaled size and two more
 *   settings. When anything was written it is credited to the texture of the
 *   material. It returns nothing.
 * Evidence: D_002F3D98 is used as a view record with the forward axis at
 *   0x18 and the position at 0x24. func_0D10D8 reserves space, func_07D2C0 is
 *   the accepted DRAW_GetRenderContext, func_0D12F0 writes the primitive and
 *   func_0D1170 credits the count to the texture key. The second context
 *   argument is 1 when the key lies in 0xA0000000 to 0xBFFFFFFF; why is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x128050, LEVEL_21.REL + 0x128050; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x128050 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right_00;
    Vec3 up_0C;
    Vec3 forward_18;
    Vec3 pos_24;
} View;

typedef struct {
    char pad_00[4];
    float size_04;
    char pad_08[0x3C];
    Vec3 pos_44;
    char pad_50[0x24];
    char axes_74[0x30];
} Element;

typedef struct Group {
    struct Group *next_00;
    char pad_04[8];
    Element *elements_0C;
    int count_10;
} Group;

typedef struct {
    char pad_00[0xC];
    int material_0C;
    float size_10;
    float f_14;
    float f_18;
} Settings;

typedef struct {
    char pad_00[8];
    Group *groups_08;
    char pad_0C[0xD8];
    Settings *settings_E4;
} Effect;

typedef struct {
    int count_00;
    unsigned int texture_04;
    char shape_08[0x98];
} Material;

typedef struct {
    char data_00[0x30];
} Primitive;

extern int D_00144080;
extern Material D_0015B598[];
extern View D_002F3D98;

extern float sqrtf(float x);
extern int func_07D2C0(int a, int b);
extern Primitive *func_0D10D8(int count, int size);
extern void func_0D1170(int amount, int key);
extern Primitive *func_0D12F0(Primitive *out, char *axes, char *shape, float size, float a, float b, int count, Vec3 *pos, int flags, int context);

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void NormalizeOr(Vec3 *out, Vec3 *v, Vec3 *other)
{
    float len;
    float inv;

    if (LengthSq(v) < 2.3841858e-07f) {
        out->x = other->x;
        out->y = other->y;
        out->z = other->z;
        return;
    }
    len = sqrtf(LengthSq(v));
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ int IsAlternate(unsigned int texture)
{
    return texture - 0xA0000000u <= 0x1FFFFFFFu;
}

void func_128050(Effect *effect)
{
    View *view = &D_002F3D98;
    Settings *s = effect->settings_E4;
    Group *g;

    for (g = effect->groups_08; g != 0; g = g->next_00) {
        Element *e = g->elements_0C;
        Element *end = e + g->count_10;

        for (; e != end; e++) {
            Vec3 away;
            Vec3 dir;
            Vec3 pos;
            unsigned int texture;
            char *axes;
            char *shape;
            float size;
            float a;
            float b;
            Primitive *out;

            Sub(&away, &e->pos_44, &view->pos_24);
            NormalizeOr(&dir, &away, &view->forward_18);
            AddScaled(&pos, &e->pos_44, &dir, e->size_04 * 0.5f);
            texture = D_0015B598[s->material_0C].texture_04;
            axes = e->axes_74;
            shape = D_0015B598[s->material_0C].shape_08;
            size = e->size_04 * s->size_10;
            a = s->f_14;
            b = s->f_18;
            out = func_0D10D8(1, 2);
            if (out != 0) {
                int alternate = IsAlternate(texture);
                int context = func_07D2C0(D_00144080, alternate);
                int count = func_0D12F0(out, axes, shape, size, a, b, 2, &pos, 0, context) - out;

                if (count != 0) {
                    func_0D1170(count, texture);
                }
            }
        }
    }
}
