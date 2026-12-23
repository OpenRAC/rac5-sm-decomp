/* RAC5 role
 * Symbol: func_0541B0
 * Name: UpdatePlayerPartHook
 * Kind: descriptive
 * Subsystem: Player / Attachments
 * Confidence: medium
 * Behavior: Update hook of a player part. It places the linked object at a
 *   bone of the body and, when the draw flag 0x10 is set, draws one textured
 *   point at a second bone with a color blended from red to a color of the
 *   table, then clears the flag.
 * Evidence: func_070370 returns the matrix of bone D_00149678, func_061D40
 *   the position of bone D_0014967C, and func_07E6F8 draws the point with a
 *   color from D_001633F8. The function at LEVEL_01:0x063210 installs the
 *   hook. Which part carries the object is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0541B0, LEVEL_21.REL + 0x0541B0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0541B0 */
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

extern PartState D_00181288;
extern int D_00149678;
extern int D_0014967C;
extern unsigned int D_0014966C;
extern unsigned int D_001AFE1C;
extern unsigned int D_001633F8[];
extern unsigned int D_0014B0F4;

extern const Matrix *func_070370(unsigned int index, int remap);
extern void func_0EA288(Matrix *out, const Matrix *left, const Matrix *right);
extern void func_061D40(Object *object, Vec4 *point, int bone);
extern unsigned int func_13FF70(float value);
extern RenderContext *func_07D2C0(unsigned int slot, int alternate);
extern void func_07E6F8(RenderContext *context, const Vec4 *point, unsigned int texture, float width, float height,
                        unsigned int color, int depth_offset);

static inline float GetScale(const Object *object)
{
    return object->class_40->variants_04[object->variant_44].model_04->skeleton_1C->scale_10;
}

static inline unsigned int LerpChannel(int from, int to, float t)
{
    return func_13FF70(t * (to - from) + from);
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
        if (D_0014B0F4 & (1 << slot))
            func_07E6F8(func_07D2C0(slot, 0), point, texture, 0.1f, 0.1f, color, 0);
    }
}

static inline void DrawBonePoint(Object *object)
{
    Vec4 point;
    unsigned int color;

    func_061D40(object, &point, D_0014967C);
    D_0014966C = (D_0014966C & 0xF800FFFF) | (D_001AFE1C << 16);
    color = LerpColor(0xAA0000FF, D_001633F8[D_00181288.color_45], D_00181288.blend_3C);
    DrawPoint(&point, D_0014966C, color);
}

static inline void PlaceLinked(Object *object)
{
    const Matrix *bone = func_070370(D_00149678, 1);

    if (bone) {
        Matrix matrix = *bone;
        float scale = GetScale(object);

        matrix.row[3][0] *= scale;
        matrix.row[3][1] *= scale;
        matrix.row[3][2] *= scale;
        object->matrix_00.row[3][3] = 1.0f;
        func_0EA288(D_00181288.linked_2C, &matrix, &object->matrix_00);
    }
}

void func_0541B0(Object *object)
{
    PlaceLinked(object);
    if (D_00181288.flags_44 & 0x10) {
        DrawBonePoint(object);
        D_00181288.flags_44 &= ~0x10;
    }
}
