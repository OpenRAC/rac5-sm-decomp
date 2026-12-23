/* RAC5 role
 * Symbol: func_063C10
 * Name: UpdatePlayerPartHook
 * Kind: descriptive
 * Subsystem: Player / Attachments
 * Confidence: medium
 * Behavior: Update hook of a player part. It places the linked object at a
 *   bone of the body and, when the draw flag 0x10 is set, draws one textured
 *   point at a second bone with a color blended from red to a color of the
 *   table, then clears the flag.
 * Evidence: func_08DD60 returns the matrix of bone D_00208CF8, func_07F200
 *   the position of bone D_00208CFC, and func_09C7A0 draws the point with a
 *   color from D_00223978. The function at LEVEL_01:0x063210 installs the
 *   hook. Which part carries the object is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x063C10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x063C10 */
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

extern PartState D_0024EA58;
extern int D_00208CF8;
extern int D_00208CFC;
extern unsigned int D_00208CEC;
extern unsigned int D_002AD6DC;
extern unsigned int D_00223978[];
extern unsigned int D_0020A774;

extern const Matrix *func_08DD60(unsigned int index, int remap);
extern void func_128350(Matrix *out, const Matrix *left, const Matrix *right);
extern void func_07F200(Object *object, Vec4 *point, int bone);
extern unsigned int func_1FF5F0(float value);
extern RenderContext *func_09B308(unsigned int slot, int alternate);
extern void func_09C7A0(RenderContext *context, const Vec4 *point, unsigned int texture, float width, float height,
                        unsigned int color, int depth_offset);

static inline float GetScale(const Object *object)
{
    return object->class_40->variants_04[object->variant_44].model_04->skeleton_1C->scale_10;
}

static inline unsigned int LerpChannel(int from, int to, float t)
{
    return func_1FF5F0(t * (to - from) + from);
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
        if (D_0020A774 & (1 << slot))
            func_09C7A0(func_09B308(slot, 0), point, texture, 0.1f, 0.1f, color, 0);
    }
}

static inline void DrawBonePoint(Object *object)
{
    Vec4 point;
    unsigned int color;

    func_07F200(object, &point, D_00208CFC);
    D_00208CEC = (D_00208CEC & 0xF800FFFF) | (D_002AD6DC << 16);
    color = LerpColor(0xAA0000FF, D_00223978[D_0024EA58.color_45], D_0024EA58.blend_3C);
    DrawPoint(&point, D_00208CEC, color);
}

static inline void PlaceLinked(Object *object)
{
    const Matrix *bone = func_08DD60(D_00208CF8, 1);

    if (bone) {
        Matrix matrix = *bone;
        float scale = GetScale(object);

        matrix.row[3][0] *= scale;
        matrix.row[3][1] *= scale;
        matrix.row[3][2] *= scale;
        object->matrix_00.row[3][3] = 1.0f;
        func_128350(D_0024EA58.linked_2C, &matrix, &object->matrix_00);
    }
}

void func_063C10(Object *object)
{
    PlaceLinked(object);
    if (D_0024EA58.flags_44 & 0x10) {
        DrawBonePoint(object);
        D_0024EA58.flags_44 &= ~0x10;
    }
}
