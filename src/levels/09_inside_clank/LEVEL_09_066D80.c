/* RAC5 role
 * Symbol: func_066D80
 * Name: DrawObjectScaled
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: high
 * Behavior: Draws an object's mesh at its position plus an offset and at a
 *   uniform scale, with the object's own rotation and colour. It sets the
 *   render states before and restores them after. An object with flag bit 5 is
 *   not drawn.
 * Evidence: The matrix is loaded with Gum_LoadMatrix, scaled with Gum_Scale
 *   and the mesh is drawn by func_084D08. The colours go to D_001E01D0 and
 *   D_001E01D4, and the second one is set back to white at the end. The
 *   callers' reason for the offset is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x066D80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x066D80 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[8];
    float u_scale;
    float v_scale;
    float scale;
} Texture;

typedef struct {
    char pad_00[0x1C];
    Texture *texture;
} Mesh;

typedef struct {
    char pad_00[4];
    Mesh *mesh;
    char pad_08[0x2C];
} Entry;

typedef struct {
    char pad_00[4];
    Entry *entries;
} Model;

typedef struct {
    unsigned int low : 7;
    unsigned int lit : 1;
    unsigned int high : 24;
} FlagBits;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char entry;
    char pad_45[2];
    unsigned char detail;
    char pad_48[8];
    void *pose;
    char pad_54[0x10];
    union {
        unsigned int word;
        FlagBits bits;
    } flags;
    unsigned int color;
    unsigned int added_color;
    char pad_70[8];
    unsigned char u;
    unsigned char v;
} Object;

typedef struct {
    unsigned int value;
} DrawColor;

extern unsigned int *D_001F0890;
extern DrawColor D_001E01D0;
extern DrawColor D_001E01D4;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_Scale(const Vec3 *scale) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void *memset(void *data, int value, unsigned int size);

extern void func_09DCC0(unsigned int color);
extern void func_09DBC0(int state);
extern void func_09DBE0(int state);
extern void func_09DD30(int a, int b);
extern void func_09DD38(int a, int b);
extern void func_09DD40(int a, int b);
extern void func_09DD48(int a, int b, int c, int d);
extern void func_09DD50(float u, float v);
extern void func_09DE58(int function, int reference, int mask);
extern void func_09DE78(int operation, int source, int destination, int a, int b);
extern void func_0A2B08(int alpha);
extern void func_089458(unsigned int value);
extern void func_089698(const float *position, int count, int a, int b);
extern void func_084D08(Mesh *mesh, void *pose, int texture, int mode, int materials, int detail,
                        float u, float v, float bias, int special, int lights);

static __inline__ int GetFlag(const Object *object, int bit)
{
    return (object->flags.word >> bit) & 1;
}

static __inline__ void SetMatrix(Matrix *out, float xx, float xy, float xz, float yx, float yy, float yz,
                                 float zx, float zy, float zz, float tx, float ty, float tz)
{
    out->m[0] = xx;
    out->m[1] = xy;
    out->m[2] = xz;
    out->m[3] = 0.0f;
    out->m[4] = yx;
    out->m[5] = yy;
    out->m[6] = yz;
    out->m[7] = 0.0f;
    out->m[8] = zx;
    out->m[9] = zy;
    out->m[10] = zz;
    out->m[11] = 0.0f;
    out->m[12] = tx;
    out->m[13] = ty;
    out->m[14] = tz;
    out->m[15] = 1.0f;
}

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

static __inline__ unsigned int GetColor(const Object *object)
{
    if (object->flags.word & 0xC0)
        return object->color;
    return 0xFFFFFFFF;
}

static __inline__ void SetColors(unsigned int color, unsigned int added)
{
    D_001E01D4.value = color;
    D_001E01D0.value = added;
}

void func_066D80(const Object *object, const Vec3 *offset, int mode, float scale)
{
    Matrix matrix;
    Vec3 size;
    const Texture *texture;
    float x;
    float y;
    float z;

    if (GetFlag(object, 5))
        return;
    func_09DD30(1, 1);
    func_09DD38(0, 1);
    func_09DD40(0, 0);
    func_09DBC0(4);
    func_09DBC0(0);
    func_09DE58(6, 0, 255);
    func_09DE78(0, 2, 3, 0, 0);
    if (object->flags.bits.lit)
        func_09DD38(4, 1);
    func_089458(*D_001F0890);
    x = object->matrix.m[12];
    y = object->matrix.m[13];
    z = object->matrix.m[14];
    x += offset->x;
    y += offset->y;
    z += offset->z;
    SetMatrix(&matrix, object->matrix.m[0], object->matrix.m[1], object->matrix.m[2], object->matrix.m[4],
              object->matrix.m[5], object->matrix.m[6], object->matrix.m[8], object->matrix.m[9],
              object->matrix.m[10], x, y, z);
    Gum_MatrixMode(2);
    Gum_LoadMatrix(&matrix);
    func_089698(&object->matrix.m[12], 2, 0, 0);
    texture = GetMesh(object)->texture;
    scale *= texture->scale;
    memset(&size, 0, sizeof(size));
    size.x = scale;
    size.y = scale;
    size.z = scale;
    Gum_Scale(&size);
    func_09DD50(texture->u_scale, -texture->v_scale);
    SetColors(GetColor(object), object->added_color);
    func_084D08(GetMesh(object), object->pose, 0, mode, 1, object->detail, object->u / 256.0f,
                object->v / 256.0f, 0.125f, 1, 0);
    func_09DCC0(0xFF7F7F7F);
    func_09DBE0(4);
    func_09DBE0(10);
    func_0A2B08(255);
    func_09DD48(0, 0, 1, 0);
    Gum_MatrixMode(3);
    Gum_LoadIdentity();
    D_001E01D4.value = 0xFFFFFFFF;
}
