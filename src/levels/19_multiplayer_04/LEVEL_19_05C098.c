/* RAC5 role
 * Symbol: func_05C098
 * Name: DrawObjectScaled
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: high
 * Behavior: Draws an object's mesh at its position plus an offset and at a
 *   uniform scale, with the object's own rotation and colour. It sets the
 *   render states before and restores them after. An object with flag bit 5 is
 *   not drawn.
 * Evidence: The matrix is loaded with Gum_LoadMatrix, scaled with Gum_Scale
 *   and the mesh is drawn by func_079E10. The colours go to D_001A5580 and
 *   D_001A5584, and the second one is set back to white at the end. The
 *   callers' reason for the offset is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x05C098; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x05C098 */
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

extern unsigned int *D_001B5A20;
extern DrawColor D_001A5580;
extern DrawColor D_001A5584;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_Scale(const Vec3 *scale) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void *memset(void *data, int value, unsigned int size);

extern void func_08F568(unsigned int color);
extern void func_08F460(int state);
extern void func_08F480(int state);
extern void func_08F5D8(int a, int b);
extern void func_08F5E0(int a, int b);
extern void func_08F5E8(int a, int b);
extern void func_08F5F0(int a, int b, int c, int d);
extern void func_08F5F8(float u, float v);
extern void func_08F700(int function, int reference, int mask);
extern void func_08F720(int operation, int source, int destination, int a, int b);
extern void func_094258(int alpha);
extern void func_07E3C0(unsigned int value);
extern void func_07E600(const float *position, int count, int a, int b);
extern void func_079E10(Mesh *mesh, void *pose, int texture, int mode, int materials, int detail,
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
    D_001A5584.value = color;
    D_001A5580.value = added;
}

void func_05C098(const Object *object, const Vec3 *offset, int mode, float scale)
{
    Matrix matrix;
    Vec3 size;
    const Texture *texture;
    float x;
    float y;
    float z;

    if (GetFlag(object, 5))
        return;
    func_08F5D8(1, 1);
    func_08F5E0(0, 1);
    func_08F5E8(0, 0);
    func_08F460(4);
    func_08F460(0);
    func_08F700(6, 0, 255);
    func_08F720(0, 2, 3, 0, 0);
    if (object->flags.bits.lit)
        func_08F5E0(4, 1);
    func_07E3C0(*D_001B5A20);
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
    func_07E600(&object->matrix.m[12], 2, 0, 0);
    texture = GetMesh(object)->texture;
    scale *= texture->scale;
    memset(&size, 0, sizeof(size));
    size.x = scale;
    size.y = scale;
    size.z = scale;
    Gum_Scale(&size);
    func_08F5F8(texture->u_scale, -texture->v_scale);
    SetColors(GetColor(object), object->added_color);
    func_079E10(GetMesh(object), object->pose, 0, mode, 1, object->detail, object->u / 256.0f,
                object->v / 256.0f, 0.125f, 1, 0);
    func_08F568(0xFF7F7F7F);
    func_08F480(4);
    func_08F480(10);
    func_094258(255);
    func_08F5F0(0, 0, 1, 0);
    Gum_MatrixMode(3);
    Gum_LoadIdentity();
    D_001A5584.value = 0xFFFFFFFF;
}
