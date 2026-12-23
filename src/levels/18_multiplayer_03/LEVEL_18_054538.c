/* RAC5 role
 * Symbol: func_054538
 * Name: UpdateHeldObjectAndGlow
 * Kind: inferred
 * Subsystem: Player / Held object
 * Confidence: medium
 * Behavior: Mesh callback of a player form. When the matrix of bone
 *   D_001A38C8 is available, its position is scaled by the mesh scale and the
 *   product with the matrix of the mesh is written to the object held in the
 *   state D_001EBBA8. When bit 4 of the state flags is set, it reads the joint
 *   point D_001A38CC, puts the texture D_0024E5DC in the material word
 *   D_001A38BC, blends the color 0xAA0000FF toward the table color of the
 *   current kind by the stored amount and calls func_08AC48 for every view
 *   whose bit is set in D_001A58C4. The flag is then cleared.
 * Evidence: The setup at LEVEL_16:0x055D20 installs this address in the
 *   callback table of the mesh. func_07CBF0 is ANIM_GetBoneMatrix and
 *   func_0897F0 is DRAW_GetRenderContext in the map. func_08AC48 is only known
 *   from its registers; that it draws a sprite of size 0.1 is inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x054538; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x054538 */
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

extern State D_001EBBA8;
extern int D_001A38C8;
extern int D_001A38CC;
extern unsigned int D_001A38BC;
extern unsigned int D_001A58C4;
extern const unsigned int D_001C4F28[];
extern int D_0024E5DC;

extern Matrix *func_07CBF0(unsigned int index, int enabled);
extern void func_102640(Matrix *out, Matrix *a, Matrix *b);
extern void func_06F6C8(void *object, float *point, int joint);
extern unsigned int func_1981B8(float value);
extern void *func_0897F0(int view, int second);
extern void func_08AC48(void *context, Vec3 *point, unsigned int material, float width, float height,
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

    color = func_1981B8(t * (int)((to >> 24) - (from >> 24)) + (int)(from >> 24)) << 24;
    color |= func_1981B8(t * (int)(((to >> 16) & 0xFF) - ((from >> 16) & 0xFF)) + (int)((from >> 16) & 0xFF)) << 16;
    color |= func_1981B8(t * (int)(((to >> 8) & 0xFF) - ((from >> 8) & 0xFF)) + (int)((from >> 8) & 0xFF)) << 8;
    color |= func_1981B8(t * (int)((to & 0xFF) - (from & 0xFF)) + (int)(from & 0xFF));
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
        if (D_001A58C4 & (1 << i))
            func_08AC48(func_0897F0(i, 0), point, material, width, height, color, 0);
    }
}

static __inline__ void PlaceHeldObject(Object *o)
{
    Matrix *bone = func_07CBF0(D_001A38C8, 1);

    if (bone != 0) {
        Matrix local = *bone;

        Scale(&local.pos, o->model->parts[o->part].mesh->skeleton->scale);
        o->matrix.w = 1.0f;
        func_102640(D_001EBBA8.held_2C, &local, &o->matrix);
    }
}

static __inline__ void DrawGlow(Object *o)
{
    Vec3 point;
    unsigned int color;

    func_06F6C8(o, &point.x, D_001A38CC);
    SetTexture(&D_001A38BC, D_0024E5DC);
    color = BlendColor(0xAA0000FF, D_001C4F28[D_001EBBA8.kind_45], D_001EBBA8.blend_3C);
    DrawInViews(&point, D_001A38BC, color, 0.1f, 0.1f);
}

void func_054538(Object *o)
{
    PlaceHeldObject(o);
    if (D_001EBBA8.bits_44 & 0x10) {
        DrawGlow(o);
        D_001EBBA8.bits_44 &= ~0x10;
    }
}
