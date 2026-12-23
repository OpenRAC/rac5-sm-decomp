/* RAC5 role
 * Symbol: func_061CE8
 * Name: UpdatePlayerPartHook
 * Kind: descriptive
 * Subsystem: Player / Attachments
 * Confidence: medium
 * Behavior: Update hook of a player part. It places the linked object at a
 *   bone of the body and, when the draw flag 0x10 is set, draws one textured
 *   point at a second bone with a color blended from red to a color of the
 *   table, then clears the flag.
 * Evidence: func_08C060 returns the matrix of bone D_001FD9F8, func_07D6C8
 *   the position of bone D_001FD9FC, and func_09AC88 draws the point with a
 *   color from D_00217BF8. The function at LEVEL_01:0x063210 installs the
 *   hook. Which part carries the object is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x061CE8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x061CE8 */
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

extern PartState D_00242558;
extern int D_001FD9F8;
extern int D_001FD9FC;
extern unsigned int D_001FD9EC;
extern unsigned int D_002A11DC;
extern unsigned int D_00217BF8[];
extern unsigned int D_001FF474;

extern const Matrix *func_08C060(unsigned int index, int remap);
extern void func_123238(Matrix *out, const Matrix *left, const Matrix *right);
extern void func_07D6C8(Object *object, Vec4 *point, int bone);
extern unsigned int func_1F42D0(float value);
extern RenderContext *func_0997F0(unsigned int slot, int alternate);
extern void func_09AC88(RenderContext *context, const Vec4 *point, unsigned int texture, float width, float height,
                        unsigned int color, int depth_offset);

static inline float GetScale(const Object *object)
{
    return object->class_40->variants_04[object->variant_44].model_04->skeleton_1C->scale_10;
}

static inline unsigned int LerpChannel(int from, int to, float t)
{
    return func_1F42D0(t * (to - from) + from);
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
        if (D_001FF474 & (1 << slot))
            func_09AC88(func_0997F0(slot, 0), point, texture, 0.1f, 0.1f, color, 0);
    }
}

static inline void DrawBonePoint(Object *object)
{
    Vec4 point;
    unsigned int color;

    func_07D6C8(object, &point, D_001FD9FC);
    D_001FD9EC = (D_001FD9EC & 0xF800FFFF) | (D_002A11DC << 16);
    color = LerpColor(0xAA0000FF, D_00217BF8[D_00242558.color_45], D_00242558.blend_3C);
    DrawPoint(&point, D_001FD9EC, color);
}

static inline void PlaceLinked(Object *object)
{
    const Matrix *bone = func_08C060(D_001FD9F8, 1);

    if (bone) {
        Matrix matrix = *bone;
        float scale = GetScale(object);

        matrix.row[3][0] *= scale;
        matrix.row[3][1] *= scale;
        matrix.row[3][2] *= scale;
        object->matrix_00.row[3][3] = 1.0f;
        func_123238(D_00242558.linked_2C, &matrix, &object->matrix_00);
    }
}

void func_061CE8(Object *object)
{
    PlaceLinked(object);
    if (D_00242558.flags_44 & 0x10) {
        DrawBonePoint(object);
        D_00242558.flags_44 &= ~0x10;
    }
}
