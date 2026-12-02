/* USA boot 0x01E6D048. Isolated gnu-ee-trial-divpad/ps2eeas body 1152 bytes.
 * First differing word at +0x4.
 * Recover the lifetime and effective alignment of the two lighting matrices and two colors
 * before comparing aggregate copies.
 */
/* SCUS_976.15 MCP transition waterfall draw and lighting packet. */
typedef struct DLIB_DISPLIST DLIB_DISPLIST;
typedef unsigned int QW __attribute__((mode(TI)));

typedef union {
    QW packed;
    float component[4];
} QWdata;

typedef struct {
    QWdata row[4];
} Matrix4;

typedef struct {
    float x;
    float y;
    float z;
} Vector3;

typedef struct {
    unsigned char unknown[8];
    float scale_u;
    float scale_v;
} TextureInfo;

typedef struct GDE_Header_PS2 {
    unsigned char unknown[0x1c];
    TextureInfo *texture;
    char *skeleton;
} GDE_Header_PS2;

extern DLIB_DISPLIST *g_displist;
extern const Matrix4 g_identityMatrix;
extern const Vector3 D_01F1E250;
extern const Vector3 D_01F1E260;
extern GDE_Header_PS2 *D_01F67D08;
extern Vector3 D_01F67D10;
extern Vector3 D_01EF0730;
extern float D_01EF0744;
extern unsigned int D_01EF07B4;
extern unsigned int *g_pPackedMatrices;

extern void SYSTEM_SetClearColor__FUi(unsigned int);
extern void DepthMask__Q34scee3Psp2Gub(unsigned char);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int);
extern void Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int);
extern void DepthFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunction(int);
extern void ANIM_SwapJointMatrixBuffers__Fi(int);
extern void SYSTEM_SetDepthTestMode__FbUi(unsigned char, unsigned int);
extern void SYSTEM_SetDepthWrite__Fb(unsigned char);
extern void TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(int, int);
extern void Color__Q34scee3Psp2GuUi(unsigned int);
extern void TexOffset__Q34scee3Psp2Guff(float, float);
extern void TexScale__Q34scee3Psp2Guff(float, float);
extern void TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(int, int);
extern void TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(int, int);
extern void StencilFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(int, unsigned char, unsigned char);
extern void StencilOp__Q34scee3Psp2GuQ44scee3Psp2Gu17EStencilOperationN21(int, int, int);
extern void AlphaFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(int, unsigned char, unsigned char);
extern void BlendFunc__Q34scee3Psp2GuQ44scee3Psp2Gu15EBlendOperationQ44scee3Psp2Gu14EBlendFunctionT2UiUi(
    int, int, int, unsigned int, unsigned int);
extern void ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(int, unsigned int, unsigned int);
extern void DepthOffset__Q34scee3Psp2Gui(int);
extern void ColorMaterial__Q34scee3Psp2GuUi(unsigned int);
extern void SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(int, const Matrix4 *);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DLIB_DISPLIST *, int, QWdata *, int);
extern void *memset(void *, int, unsigned int);
extern void ANIM_Begin__Fv(void);
extern void ANIM_SetAllComponentsDefault__FP16GDE_SkeletonInfo(char *);
extern void ANIM_End__Fv(void);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);
extern void Translate__Q34scee3Psp3GumPC14ScePspFVector3(const Vector3 *);
extern void Scale__Q34scee3Psp3GumPC14ScePspFVector3(const Vector3 *);
extern void RotateZ__Q34scee3Psp3Gumf(float);
extern void RotateX__Q34scee3Psp3Gumf(float);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix4 *);
extern float sqrtf(float);
extern void SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(
    GDE_Header_PS2 *, unsigned int *, unsigned int, int, unsigned char, unsigned int,
    float, float, unsigned char, float, unsigned char);

void MCPTRANS_FALL_Render__Fv(void)
{
    Matrix4 attenuation;
    Matrix4 position;
    Matrix4 model;
    QWdata ambient;
    QWdata diffuse;
    DLIB_DISPLIST *list;

    SYSTEM_SetClearColor__FUi(D_01EF07B4);
    DepthMask__Q34scee3Psp2Gub(0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    DepthFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunction(6);
    ANIM_SwapJointMatrixBuffers__Fi(-1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    SYSTEM_SetDepthWrite__Fb(1);
    DepthMask__Q34scee3Psp2Gub(0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(11);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(12);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(13);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(14);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
    TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(0, 0);
    Color__Q34scee3Psp2GuUi(0xffffffff);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(5);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(17);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(3);
    TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(1, 1);
    TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
    StencilFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(1, 255, 255);
    StencilOp__Q34scee3Psp2GuQ44scee3Psp2Gu17EStencilOperationN21(0, 0, 2);
    AlphaFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(6, 0, 255);
    BlendFunc__Q34scee3Psp2GuQ44scee3Psp2Gu15EBlendOperationQ44scee3Psp2Gu14EBlendFunctionT2UiUi(
        0, 2, 10, 0xffffffff, 0xffffffff);
    ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(3, 0, 0xffffff);
    DepthOffset__Q34scee3Psp2Gui(0);
    ColorMaterial__Q34scee3Psp2GuUi(7);
    SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(2, &g_identityMatrix);

    list = g_displist;
    attenuation = g_identityMatrix;
    position = g_identityMatrix;
    attenuation.row[0].component[0] = D_01F1E250.x;
    attenuation.row[0].component[1] = D_01F1E260.x;
    attenuation.row[0].component[2] = 0.0f;
    attenuation.row[1].component[0] = D_01F1E250.y;
    attenuation.row[1].component[1] = D_01F1E260.y;
    attenuation.row[1].component[2] = 0.0f;
    attenuation.row[2].component[0] = D_01F1E250.z;
    attenuation.row[2].component[1] = D_01F1E260.z;
    attenuation.row[2].component[2] = 0.0f;
    position.row[0].component[0] = 127.0f;
    position.row[0].component[1] = 127.0f;
    position.row[0].component[2] = 50.0f;
    position.row[1].component[0] = 50.0f;
    position.row[1].component[1] = 127.0f;
    position.row[1].component[2] = 127.0f;
    position.row[2].component[0] = 0.0f;
    position.row[2].component[1] = 0.0f;
    position.row[2].component[2] = 0.0f;
    position.row[3].component[0] = 40.0f;
    position.row[3].component[1] = 40.0f;
    position.row[3].component[2] = 40.0f;
    position.row[3].component[3] = 127.0f;
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 0x15, attenuation.row, 3);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 0x18, position.row, 4);
    memset(&ambient, 0, sizeof ambient);
    memset(&diffuse, 0, sizeof diffuse);
    diffuse.component[3] = 0.0f;
    ambient.component[3] = 255.0f;
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 1, &ambient, 1);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 2, &diffuse, 1);

    if (D_01F67D08) {
        float x;
        float y;
        float z;
        float scale;

        ANIM_Begin__Fv();
        ANIM_SetAllComponentsDefault__FP16GDE_SkeletonInfo(D_01F67D08->skeleton);
        ANIM_End__Fv();
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
        LoadIdentity__Q34scee3Psp3Gumv();
        Translate__Q34scee3Psp3GumPC14ScePspFVector3(&D_01F67D10);
        Scale__Q34scee3Psp3GumPC14ScePspFVector3(&D_01EF0730);
        RotateZ__Q34scee3Psp3Gumf(D_01EF0744);
        RotateX__Q34scee3Psp3Gumf(0x1.921cacp+0f);
        UpdateMatrix__Q34scee3Psp3Gumv();
        TexScale__Q34scee3Psp2Guff(D_01F67D08->texture->scale_u, -D_01F67D08->texture->scale_v);
        Color__Q34scee3Psp2GuUi(0xffffff);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&model);
        x = model.row[2].component[0];
        y = model.row[2].component[1];
        z = model.row[2].component[2];
        scale = 1.0f / sqrtf(x * x + y * y + z * z);
        SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(
            D_01F67D08, g_pPackedMatrices, 0, 0, 1, 0, 0.0f, 0.0f, 0, scale, 0);
    }
}
