/* Pinned GCC and SN link: 760 of 752 bytes, first differing word at +0x00.
 * Retry with a measured representation of the matrix row copies.
 */

/* USA Pokitaru drawing path with a translated model matrix and uniform scale. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 rows[4];
} Matrix4;

typedef struct {
    char pad00[8];
    float width, height, scale;
} ModelScale;

typedef struct Model {
    char pad00[0x1C];
    ModelScale *dimensions;
} Model;

typedef struct {
    char pad00[4];
    Model *model;
    char pad08[0x34 - 8];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
} ModelSet;

typedef struct {
    Matrix4 transform;
    ModelSet *models;
    unsigned char model_index;
    char pad45[2];
    unsigned char lod;
    char pad48[8];
    void *render_data;
    char pad54[0x64 - 0x54];
    union {
        unsigned int word;
        struct {
            unsigned int low : 5;
            unsigned int hidden : 1;
            unsigned int color_flags : 2;
        } bits;
        unsigned char low_byte;
    } flags;
    unsigned int color;
    unsigned int render_flags;
    char pad70[8];
    unsigned char u, v;
} RenderObject;

extern void Gum_MatrixMode(int)
    __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const Matrix4 *)
    __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_Scale(const Vec3 *)
    __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_LoadIdentity(void)
    __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void *memset(void *, int, unsigned int);
extern void func_0A0A80(int, int);
extern void func_0A0A88(int, int);
extern void func_0A0A90(int, int);
extern void func_0A0908(int);
extern void func_0A0BA8(int, int, int);
extern void func_0A0BC8(int, int, int, int, int);
extern void func_08CD00(unsigned int);
extern void func_08CF40(int, int, int, int);
extern void func_0A0AA0(float, float);
extern void func_088350(Model *, void *, int, int, int, int, int, int, float, float, float);
extern void func_0A0A08(unsigned int);
extern void func_0A0928(int);
extern void func_0A5858(int);
extern void func_0A0A98(int, int, int, int);
extern unsigned int *D_00206D90;
extern unsigned int D_001F63D4;
extern unsigned int D_001F63D0;

void func_06A180(RenderObject *object, const Vec3 *translation, float scale, int mode)
{
    Matrix4 transform;
    Vec3 model_scale;
    ModelScale *dimensions;
    float x, y, z;

    if (object->flags.bits.hidden)
        return;

    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 255);
    func_0A0BC8(0, 2, 3, 0, 0);
    if (object->flags.low_byte & 0x80)
        func_0A0A88(4, 1);

    func_08CD00(*D_00206D90);
    x = object->transform.rows[3].x + translation->x;
    y = object->transform.rows[3].y + translation->y;
    z = object->transform.rows[3].z + translation->z;
    transform.rows[0].x = object->transform.rows[0].x;
    transform.rows[0].y = object->transform.rows[0].y;
    transform.rows[0].z = object->transform.rows[0].z;
    transform.rows[0].w = 0.0f;
    transform.rows[1].x = object->transform.rows[1].x;
    transform.rows[1].y = object->transform.rows[1].y;
    transform.rows[1].z = object->transform.rows[1].z;
    transform.rows[1].w = 0.0f;
    transform.rows[2].x = object->transform.rows[2].x;
    transform.rows[2].y = object->transform.rows[2].y;
    transform.rows[2].z = object->transform.rows[2].z;
    transform.rows[2].w = 0.0f;
    transform.rows[3].x = x;
    transform.rows[3].y = y;
    transform.rows[3].z = z;
    transform.rows[3].w = 1.0f;
    Gum_MatrixMode(2);
    Gum_LoadMatrix(&transform);
    func_08CF40((int)&object->transform.rows[3], 2, 0, 0);

    dimensions = object->models->entries[object->model_index].model->dimensions;
    scale *= dimensions->scale;
    memset(&model_scale, 0, sizeof(model_scale));
    model_scale.x = scale;
    model_scale.y = scale;
    model_scale.z = scale;
    Gum_Scale(&model_scale);
    func_0A0AA0(dimensions->width, -dimensions->height);

    D_001F63D4 = object->flags.bits.color_flags ? object->color : 0xFFFFFFFFu;
    D_001F63D0 = object->render_flags;
    func_088350(object->models->entries[object->model_index].model, object->render_data,
                0, mode, 1, object->lod, 1, 0,
                object->u * 0.00390625f, object->v * 0.00390625f, 0.125f);

    func_0A0A08(0xFF7F7F7Fu);
    func_0A0928(4);
    func_0A0928(10);
    func_0A5858(255);
    func_0A0A98(0, 0, 1, 0);
    Gum_MatrixMode(3);
    Gum_LoadIdentity();
    D_001F63D4 = 0xFFFFFFFFu;
}
