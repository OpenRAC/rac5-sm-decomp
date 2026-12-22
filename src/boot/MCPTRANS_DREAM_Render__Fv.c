/* RAC5 role
 * Symbol: MCPTRANS_DREAM_Render__Fv
 * Name: MCPTRANS_DREAM_Render
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Sets the graphics state for the dream transition, uploads two light
 *   directions, their colors, a tint and an ambient color, then draws the
 *   transition model with its own translation, scale and turn. The inverse
 *   length of the matrix depth axis is passed to the mesh call. Draws nothing
 *   further when the model is not loaded.
 * Evidence: The boot symbol table names this address.
 *   SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4 draws the model at
 *   D_01F67DA0, which MCPTRANS_DREAM_Init__Fb loads. The display-list slots 21
 *   and 24 receive the two light matrices.
 * Scope: SCUS_976.15, BOOT 0x01E6DAD0, one placement
 */

/* USA boot 0x01E6DAD0, 1332 bytes. The light directions are written first, one
 * light at a time, then the light colors.
 */
typedef struct {
    float values[16];
} Matrix4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char unknown[8];
    float u_scale;
    float v_scale;
} ModelTexture;

typedef struct GdeSkeleton GdeSkeleton;
typedef struct {
    unsigned char unknown[0x1C];
    ModelTexture *texture;
    GdeSkeleton *skeleton;
} GdeHeader;

typedef struct DisplayList DisplayList;
typedef struct {
    unsigned int qw __attribute__((mode(TI)));
} QWdata;

typedef union {
    Matrix4 matrix;
    QWdata packet[4];
} MatrixUpload;

typedef union {
    float values[4];
    QWdata packet;
} VectorUpload;

extern const Matrix4 g_identityMatrix;
extern DisplayList *g_displist;
extern unsigned int *g_pPackedMatrices;
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);

extern void DepthMask__Q34scee3Psp2Gub(int);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int);
extern void Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int);
extern void DepthFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunction(int);
extern void ANIM_SwapJointMatrixBuffers__Fi(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetDepthWrite__Fb(int);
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
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DisplayList *, int, QWdata *, int);

extern void ANIM_Begin__Fv(void);
extern void ANIM_SetAllComponentsDefault__FP16GDE_SkeletonInfo(GdeSkeleton *);
extern void ANIM_End__Fv(void);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);
extern void Translate__Q34scee3Psp3GumPC14ScePspFVector3(const Vec3 *);
extern void Scale__Q34scee3Psp3GumPC14ScePspFVector3(const Vec3 *);
extern void RotateY__Q34scee3Psp3Gumf(float);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix4 *);
extern void SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(
    GdeHeader *, unsigned int *, unsigned int, int, int, unsigned int,
    float, float, int, float, int);

extern GdeHeader *D_01F67DA0;
extern const Vec3 D_01F1E2F8;
extern const Vec3 D_01F1E308;
extern Vec3 D_01EF07D0;
extern Vec3 mcptrans_dream_dstVec;
extern float D_01EF07E0;

void MCPTRANS_DREAM_Render__Fv(void)
{
    MatrixUpload axes;
    MatrixUpload lighting;
    Vec3 first;
    Vec3 second;
    VectorUpload tint;
    VectorUpload ambient;
    Matrix4 current;
    DisplayList *dl;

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
    Color__Q34scee3Psp2GuUi(0xFFFFFFFFU);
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
        0, 2, 10, 0xFFFFFFFFU, 0xFFFFFFFFU);
    ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(3, 0, 0xFFFFFFU);
    DepthOffset__Q34scee3Psp2Gui(0);
    ColorMaterial__Q34scee3Psp2GuUi(7);
    SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(2, &g_identityMatrix);

    axes.matrix = g_identityMatrix;
    lighting.matrix = g_identityMatrix;
    first = D_01F1E2F8;
    second = D_01F1E308;

    axes.matrix.values[0] = first.x;
    axes.matrix.values[4] = first.y;
    axes.matrix.values[8] = first.z;
    axes.matrix.values[1] = second.x;
    axes.matrix.values[5] = second.y;
    axes.matrix.values[9] = second.z;
    axes.matrix.values[2] = 0.0f;
    axes.matrix.values[6] = 0.0f;
    axes.matrix.values[10] = 0.0f;
    lighting.matrix.values[0] = 127.0f;
    lighting.matrix.values[1] = 127.0f;
    lighting.matrix.values[2] = 50.0f;
    lighting.matrix.values[4] = 50.0f;
    lighting.matrix.values[5] = 127.0f;
    lighting.matrix.values[6] = 127.0f;
    lighting.matrix.values[8] = 0.0f;
    lighting.matrix.values[9] = 0.0f;
    lighting.matrix.values[10] = 0.0f;
    lighting.matrix.values[12] = 40.0f;
    lighting.matrix.values[13] = 40.0f;
    lighting.matrix.values[14] = 40.0f;
    lighting.matrix.values[15] = 127.0f;

    dl = g_displist;
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 21, axes.packet, 3);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 24, lighting.packet, 4);
    memset(&tint, 0, sizeof(tint));
    memset(&ambient, 0, sizeof(ambient));
    ambient.values[3] = 0.0f;
    tint.values[3] = 255.0f;
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 1, &tint.packet, 1);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 2, &ambient.packet, 1);

    if (D_01F67DA0) {
        ModelTexture *texture;
        float x, y, z;
        float inverse_scale;

        ANIM_Begin__Fv();
        ANIM_SetAllComponentsDefault__FP16GDE_SkeletonInfo(D_01F67DA0->skeleton);
        ANIM_End__Fv();
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
        LoadIdentity__Q34scee3Psp3Gumv();
        Translate__Q34scee3Psp3GumPC14ScePspFVector3(&D_01EF07D0);
        Scale__Q34scee3Psp3GumPC14ScePspFVector3(&mcptrans_dream_dstVec);
        RotateY__Q34scee3Psp3Gumf(-D_01EF07E0);
        UpdateMatrix__Q34scee3Psp3Gumv();
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&current);
        texture = D_01F67DA0->texture;
        TexScale__Q34scee3Psp2Guff(texture->u_scale, -texture->v_scale);
        Color__Q34scee3Psp2GuUi(0xFFFFFFU);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
        x = current.values[8];
        y = current.values[9];
        z = current.values[10];
        inverse_scale = 1.0f / sqrtf(x * x + y * y + z * z);
        SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(
            D_01F67DA0, g_pPackedMatrices, 0, 0, 1, 0, 0.0f, 0.0f, 0, inverse_scale, 0);
    }
}
