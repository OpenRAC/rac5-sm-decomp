/* RAC5 role
 * Symbol: func_04F058
 * Name: UpdateHeldObjectAndGlow
 * Kind: inferred
 * Subsystem: Player / Held object
 * Confidence: medium
 * Behavior: Mesh callback of a player form. When the matrix of bone
 *   D_00104B28 is available, its position is scaled by the mesh scale and the
 *   product with the matrix of the mesh is written to the object held in the
 *   state D_00143158. When bit 4 of the state flags is set, it reads the joint
 *   point D_00104B2C, puts the texture D_00171A9C in the material word
 *   D_00104B1C, blends the color 0xAA0000FF toward the table color of the
 *   current kind by the stored amount and calls func_078A40 for every view
 *   whose bit is set in D_00106B24. The flag is then cleared.
 * Evidence: The setup at LEVEL_16:0x055D20 installs this address in the
 *   callback table of the mesh. func_06AEE0 is ANIM_GetBoneMatrix and
 *   func_077648 is DRAW_GetRenderContext in the map. func_078A40 is only known
 *   from its registers; that it draws a sprite of size 0.1 is inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x04F058; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x04F058 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[3][4];
    Vec3 pos;
    float w;
} Matrix;

typedef struct {
    char pad_00[0x10];
    float scale;
} Skeleton;

typedef struct {
    char pad_00[0x1C];
    Skeleton *skeleton;
} Mesh;

typedef struct {
    char pad_00[4];
    Mesh *mesh;
    char pad_08[0x2C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char part;
} Object;

typedef struct {
    char pad_00[0x2C];
    Matrix *held_2C;
    char pad_30[0xC];
    float blend_3C;
    char pad_40[4];
    unsigned char bits_44;
    unsigned char kind_45;
} State;

extern State D_00143158;
extern int D_00104B28;
extern int D_00104B2C;
extern unsigned int D_00104B1C;
extern unsigned int D_00106B24;
extern const unsigned int D_00124A28[];
extern int D_00171A9C;

extern Matrix *func_06AEE0(unsigned int index, int enabled);
extern void func_0DC2B0(Matrix *out, Matrix *a, Matrix *b);
extern void func_05F008(void *object, float *point, int joint);
extern unsigned int func_0F9448(float value);
extern void *func_077648(int view, int second);
extern void func_078A40(void *context, Vec3 *point, unsigned int material, float width, float height,
                        unsigned int color, int e);

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    unsigned int color;

    color = func_0F9448(t * (int)((to >> 24) - (from >> 24)) + (int)(from >> 24)) << 24;
    color |= func_0F9448(t * (int)(((to >> 16) & 0xFF) - ((from >> 16) & 0xFF)) + (int)((from >> 16) & 0xFF)) << 16;
    color |= func_0F9448(t * (int)(((to >> 8) & 0xFF) - ((from >> 8) & 0xFF)) + (int)((from >> 8) & 0xFF)) << 8;
    color |= func_0F9448(t * (int)((to & 0xFF) - (from & 0xFF)) + (int)(from & 0xFF));
    return color;
}

static __inline__ void SetTexture(unsigned int *material, int texture)
{
    *material = (*material & 0xF800FFFF) | (texture << 16);
}

static __inline__ void DrawInViews(Vec3 *point, unsigned int material, unsigned int color, float width, float height)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_00106B24 & (1 << i))
            func_078A40(func_077648(i, 0), point, material, width, height, color, 0);
    }
}

static __inline__ void PlaceHeldObject(Object *o)
{
    Matrix *bone = func_06AEE0(D_00104B28, 1);

    if (bone != 0) {
        Matrix local = *bone;

        Scale(&local.pos, o->model->parts[o->part].mesh->skeleton->scale);
        o->matrix.w = 1.0f;
        func_0DC2B0(D_00143158.held_2C, &local, &o->matrix);
    }
}

static __inline__ void DrawGlow(Object *o)
{
    Vec3 point;
    unsigned int color;

    func_05F008(o, &point.x, D_00104B2C);
    SetTexture(&D_00104B1C, D_00171A9C);
    color = BlendColor(0xAA0000FF, D_00124A28[D_00143158.kind_45], D_00143158.blend_3C);
    DrawInViews(&point, D_00104B1C, color, 0.1f, 0.1f);
}

void func_04F058(Object *o)
{
    PlaceHeldObject(o);
    if (D_00143158.bits_44 & 0x10) {
        DrawGlow(o);
        D_00143158.bits_44 &= ~0x10;
    }
}
