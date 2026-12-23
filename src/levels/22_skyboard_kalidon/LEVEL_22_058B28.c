/* RAC5 role
 * Symbol: func_058B28
 * Name: UpdatePlayerPartHook
 * Kind: descriptive
 * Subsystem: Player / Attachments
 * Confidence: medium
 * Behavior: Update hook of a player part. It places the linked object at a
 *   bone of the body and, when the draw flag 0x10 is set, draws one textured
 *   point at a second bone with a color blended from red to a color of the
 *   table, then clears the flag.
 * Evidence: func_07D0A8 returns the matrix of bone D_00153D78, func_06FA70
 *   the position of bone D_00153D7C, and func_08B480 draws the point with a
 *   color from D_0016C0F8. The function at LEVEL_01:0x063210 installs the
 *   hook. Which part carries the object is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x058B28; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x058B28 */
typedef struct {
    float row[4][4];
} Matrix;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x10];
    float scale_10;
} Skeleton;

typedef struct {
    char pad_00[0x1C];
    const Skeleton *skeleton_1C;
} Model;

typedef struct {
    char pad_00[4];
    const Model *model_04;
    char pad_08[0x2C];
} Variant;

typedef struct {
    char pad_00[4];
    const Variant *variants_04;
} Class;

typedef struct {
    Matrix matrix_00;
    const Class *class_40;
    unsigned char variant_44;
} Object;

typedef struct RenderContext RenderContext;

typedef struct {
    char pad_00[0x2C];
    Matrix *linked_2C;
    char pad_30[0xC];
    float blend_3C;
    char pad_40[4];
    unsigned char flags_44;
    unsigned char color_45;
} PartState;

extern PartState D_0018AD58;
extern int D_00153D78;
extern int D_00153D7C;
extern unsigned int D_00153D6C;
extern unsigned int D_001ED99C;
extern unsigned int D_0016C0F8[];
extern unsigned int D_001557F4;

extern const Matrix *func_07D0A8(unsigned int index, int remap);
extern void func_0FD6F8(Matrix *out, const Matrix *left, const Matrix *right);
extern void func_06FA70(Object *object, Vec4 *point, int bone);
extern unsigned int func_14A630(float value);
extern RenderContext *func_089FE8(unsigned int slot, int alternate);
extern void func_08B480(RenderContext *context, const Vec4 *point, unsigned int texture, float width, float height,
                        unsigned int color, int depth_offset);

static inline float GetScale(const Object *object)
{
    return object->class_40->variants_04[object->variant_44].model_04->skeleton_1C->scale_10;
}

static inline unsigned int LerpChannel(int from, int to, float t)
{
    return func_14A630(t * (to - from) + from);
}

static inline unsigned int LerpColor(unsigned int from, unsigned int to, float t)
{
    unsigned int color = LerpChannel(from >> 24, to >> 24, t) << 24;

    color |= LerpChannel((from >> 16) & 0xFF, (to >> 16) & 0xFF, t) << 16;
    color |= LerpChannel((from >> 8) & 0xFF, (to >> 8) & 0xFF, t) << 8;
    color |= LerpChannel(from & 0xFF, to & 0xFF, t);
    return color;
}

static inline void DrawPoint(const Vec4 *point, unsigned int texture, unsigned int color)
{
    unsigned int slot;

    for (slot = 0; slot < 1; slot++) {
        if (D_001557F4 & (1 << slot))
            func_08B480(func_089FE8(slot, 0), point, texture, 0.1f, 0.1f, color, 0);
    }
}

static inline void DrawBonePoint(Object *object)
{
    Vec4 point;
    unsigned int color;

    func_06FA70(object, &point, D_00153D7C);
    D_00153D6C = (D_00153D6C & 0xF800FFFF) | (D_001ED99C << 16);
    color = LerpColor(0xAA0000FF, D_0016C0F8[D_0018AD58.color_45], D_0018AD58.blend_3C);
    DrawPoint(&point, D_00153D6C, color);
}

static inline void PlaceLinked(Object *object)
{
    const Matrix *bone = func_07D0A8(D_00153D78, 1);

    if (bone) {
        Matrix matrix = *bone;
        float scale = GetScale(object);

        matrix.row[3][0] *= scale;
        matrix.row[3][1] *= scale;
        matrix.row[3][2] *= scale;
        object->matrix_00.row[3][3] = 1.0f;
        func_0FD6F8(D_0018AD58.linked_2C, &matrix, &object->matrix_00);
    }
}

void func_058B28(Object *object)
{
    PlaceLinked(object);
    if (D_0018AD58.flags_44 & 0x10) {
        DrawBonePoint(object);
        D_0018AD58.flags_44 &= ~0x10;
    }
}
