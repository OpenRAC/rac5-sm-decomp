/* USA LEVEL_01.REL:0x085AF0, GDEMESH_RenderTieMeshImmediate.
 * The 1044-byte body excludes the following zero alignment word.
 * Pinned GNU EE -O2 -G0 links 1036 bytes at all 20 reviewed placements
 * with observed local bindings. First difference +0xC, in the entry
 * schedule. It retains the 23 call roles in order and both reference
 * passes, including the first-pass submissions repeated by the second
 * pass when material activation is disabled.
 * Reopen by reconciling the C++ bool carriers with caller declarations
 * and reviewing the packet clears and call-site scheduling.
 */
typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    unsigned int words[4];
} DLIB_GIFTAG;

typedef struct {
    float x, y, z;
} ScePspFVector3;

typedef struct {
    float x, y, z, w;
} Vector4;

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct {
    float m[16];
} ScePspFMatrix4;

typedef struct DLIB_DISPLIST DLIB_DISPLIST;

typedef struct Material_PS2 {
    unsigned char record[0xF8];
} Material_PS2;

typedef struct {
    unsigned char unknown[2];
    unsigned char material_index;
    unsigned char mask_bit;
    unsigned int bytes;
    Quadword *data;
} TieReference;

typedef struct {
    unsigned char prefix[4];
    float scale;
    unsigned char unknown[4];
    unsigned int reference_count;
    const TieReference *references;
    unsigned char suffix[0x10];
} TiePart;

typedef struct GDE_Header_PS2 {
    unsigned int unknown00;
    unsigned int kind;
    unsigned int unknown08;
    const Material_PS2 *materials;
    unsigned char unknown10[0xC];
    const char *parts;
} GDE_Header_PS2;

extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag[];
extern const Vector4 D_0020FD40;
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern void func_08CF40(int, int, int, int);
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int) __asm__("func_0A1D08");
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void PushMatrix__Q34scee3Psp3Gumv(void);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const MATRIX4 *);
extern void DirtyAllMatricies__Q34scee3Psp3Gumv(void);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void Scale__Q34scee3Psp3GumPC14ScePspFVector3(const ScePspFVector3 *);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(ScePspFMatrix4 *);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DLIB_DISPLIST *, int, Quadword *, int);
extern void SYSTEM_UpdateMatricies__Fv(void) __asm__("func_0A1C30");
extern void func_0A0A90(int, int);
extern void TexScale__Q34scee3Psp2Guff(float, float) __asm__("func_0A0AA0");
extern void MATERIAL_Activate__FPC12Material_PS2UiUib(const Material_PS2 *, unsigned int,
                                                     unsigned int, unsigned char) __asm__("func_0941B0");
extern void dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *, Quadword *, int);
extern void PopMatrix__Q34scee3Psp3Gumv(void);

static __inline__ void queue_vector(int *list, unsigned int command, const Vector4 *value)
{
    int cursor;

    *(DLIB_GIFTAG *)list[2] = g_cntTag[0];
    *(Quadword *)list[1] = 0;
    *(unsigned int *)(list[1] + 0xC) = command;
    *(Quadword *)(list[1] + 0x10) = *(const Quadword *)value;
    *(unsigned short *)list[2] = 2;
    cursor = list[1];
    list[1] = cursor + 0x30;
    list[2] = cursor + 0x20;
}

void func_085AF0(MATRIX4 *matrix, const GDE_Header_PS2 *mesh, unsigned char index,
                 unsigned int mask, unsigned char use_materials,
                 unsigned char special_microcode, unsigned char prepare_matrix)
{
    Vector4 first __attribute__((aligned(16)));
    Vector4 second __attribute__((aligned(16)));
    ScePspFVector3 scale;
    ScePspFMatrix4 scaled;
    Vector4 inverse __attribute__((aligned(16)));
    const TiePart *part;
    int *list;
    unsigned int i;
    float inv_length;

    if (mesh->kind != 0x10000004)
        return;

    list = *(int **)(db_dlist + 0x54);
    if (prepare_matrix)
        func_08CF40((int)&matrix->m[12], 2, 0, 0);

    memset(&first, 0, sizeof(first));
    first.w = 1.0f;
    second = D_0020FD40;
    queue_vector(list, 0x6C01001C, &first);
    queue_vector(list, 0x6C01001D, &second);

    if (special_microcode)
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0x14);
    else
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0x12);

    part = (const TiePart *)(mesh->parts + 8) + index;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
    PushMatrix__Q34scee3Psp3Gumv();
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(matrix);
    DirtyAllMatricies__Q34scee3Psp3Gumv();
    UpdateMatrix__Q34scee3Psp3Gumv();
    scale.x = part->scale * 0.01f;
    scale.y = part->scale * 0.01f;
    scale.z = part->scale * 0.01f;
    Scale__Q34scee3Psp3GumPC14ScePspFVector3(&scale);
    UpdateMatrix__Q34scee3Psp3Gumv();
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&scaled);
    inv_length = 1.0f / sqrtf(scaled.m[8] * scaled.m[8] +
                              scaled.m[9] * scaled.m[9] +
                              scaled.m[10] * scaled.m[10]);
    memset(&inverse, 0, sizeof(inverse));
    inverse.w = 1.0f;
    inverse.z = inv_length;
    inverse.x = inv_length;
    inverse.y = inv_length;
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai((DLIB_DISPLIST *)list, 0,
                                                (Quadword *)&inverse, 1);
    SYSTEM_UpdateMatricies__Fv();
    func_0A0A90(0, 0);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);

    for (i = 0; i < part->reference_count; i++) {
        const TieReference *ref = &part->references[i];
        if ((mask & (1U << (ref->mask_bit & 31))) && !use_materials) {
            dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(
                *(DLIB_DISPLIST **)(db_dlist + 0x54), ref->data, ref->bytes >> 4);
        }
    }
    for (i = 0; i < part->reference_count; i++) {
        const TieReference *ref = &part->references[i];
        if (mask & (1U << (ref->mask_bit & 31))) {
            if (use_materials)
                MATERIAL_Activate__FPC12Material_PS2UiUib(&mesh->materials[ref->material_index],
                                                         0, 1, 0);
            dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(
                *(DLIB_DISPLIST **)(db_dlist + 0x54), ref->data, ref->bytes >> 4);
        }
    }
    PopMatrix__Q34scee3Psp3Gumv();
    UpdateMatrix__Q34scee3Psp3Gumv();
}
