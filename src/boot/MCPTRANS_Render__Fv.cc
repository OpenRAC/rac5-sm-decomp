/* RAC5 role
 * Symbol: MCPTRANS_Render__Fv
 * Name: MCPTRANS_Render
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Draws one frame of the transition between levels. It draws the
 *   visible sky models, then either an animated character model or, in
 *   transition state 1, the ship, with light directions and colors that depend
 *   on the state. It copies the previous matrices of the exhaust emitters and
 *   computes the new ones. When the picture is enabled it draws a textured
 *   quad of the target planet, and in state 2 six moving segments behind the
 *   character. At the end it prints the planet name with its fade value, a
 *   text window in state 3, and moves the transition sound to the position of
 *   the model.
 * Evidence: The boot symbol table names this address, mcptrans_textState,
 *   g_planetTextAlpha, g_bSkyboardInSpace and MCPTRANS_planetNames. The models
 *   drawn are those that MCPTRANS_Init__Fb loads, and func_01E6BEA8 computes
 *   an emitter matrix from a bone. The meaning of the state values is read
 *   from what each branch draws.
 * Scope: SCUS_976.15, BOOT 0x01E6A9E8, one placement
 */

/* USA boot 0x01E6A9E8, 5308 bytes. The locals of separate blocks share stack
 * space.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float u;
    float v;
} Vec2;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 front;
} Matrix3;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix4;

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

typedef struct {
    unsigned int bone;
    int pad4;
    Matrix4 matrix;
} Emitter;

typedef struct {
    Emitter emitters[2];
} EmitterPair;

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    short pad_x;
    short pad_y;
    const char *text;
    unsigned char pad18[8];
    int field20;
    unsigned char pad24[0x30];
} FontPrintWindowData;

typedef struct {
    unsigned char pad00[0x24];
    Vec3 position;
} PositionalSound;

typedef struct HudOffset HudOffset;
typedef struct DisplayList DisplayList;

extern "C" {
extern const Matrix4 g_identityMatrix;
extern const Vec3 D_01F1E0E8;
extern const Vec3 D_01F1E0F8;
extern const Vec3 D_01F1E108;
extern DisplayList *g_displist;
extern unsigned int *g_pPackedMatrices;
extern int mcptrans_textState;
extern int mcptrans_level;
extern int mcptrans_level_index;
extern PositionalSound *mcptrans_shutdown_sound;
extern unsigned int g_MCP_FrameSwapColor;
extern unsigned char g_bSkyboardInSpace;
extern float g_planetTextAlpha;
extern char MCPTRANS_planetNames[][64];
extern unsigned int D_01EDE350;
extern unsigned char D_01EDE354;
extern unsigned char D_01EDE35C;
extern float D_01EF0370;
extern unsigned int D_01EF0394;
extern unsigned int D_01EF0398;
extern EmitterPair D_01EF03A0;
extern EmitterPair D_01EF0430;
extern Vec3 D_01EF04C0[2];
extern EmitterPair D_01EF04E0;
extern float D_01EF05FC;
extern Vec4 D_01EF0600;
extern Vec3 D_01EF0610;
extern Matrix4 D_01F66C80[];
extern unsigned int D_01F66E80[];
extern Vec3 D_01F66EA0;
extern float D_01F66EAC;
extern float D_01F66EB0;
extern unsigned int D_01F66EB8[];
extern void *D_01F66EF0;
extern GdeHeader *D_01F66EF4;
extern unsigned int D_01F66EF8[2];
extern Vec3 D_01F66F00;
extern Vec3 D_01F66F20;
extern Matrix4 D_01F66F30;
extern Matrix4 D_01F66F70;
extern Vec3 D_01F66FB0;
extern Vec3 D_01F66FC0;
extern char D_01F66FE8[];
extern EmitterPair D_01F677F0;
extern EmitterPair D_01F67880;
extern EmitterPair D_01F67910;

extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern void ANIM_SwapJointMatrixBuffers__Fi(int);
extern void ANIM_Begin__Fv(void);
extern void ANIM_SetAllComponentsDefault__FP16GDE_SkeletonInfo(GdeSkeleton *);
extern void ANIM_End__Fv(void);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);
extern void Scale__Q34scee3Psp3GumPC14ScePspFVector3(const Vec3 *);
extern void Translate__Q34scee3Psp3GumPC14ScePspFVector3(const Vec3 *);
extern void RotateY__Q34scee3Psp3Gumf(float);
extern void RotateZ__Q34scee3Psp3Gumf(float);
extern void MultMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(const Matrix4 *);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(Matrix4 *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DisplayList *, int, void *, int);
extern void UTIL_SetupTextureState__Fv(void);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void DepthMask__Q34scee3Psp2Gub(int);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(unsigned int);
extern void Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(unsigned int);
extern void TexScale__Q34scee3Psp2Guff(float, float);
extern void TexOffset__Q34scee3Psp2Guff(float, float);
extern void TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(int, int);
extern void TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(int, int);
extern void TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(int, int);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void DepthOffset__Q34scee3Psp2Gui(int);
extern void Color__Q34scee3Psp2GuUi(unsigned int);
extern void Material__Q34scee3Psp2GuUiUi(unsigned int, unsigned int);
extern void BlendFunc__Q34scee3Psp2GuQ44scee3Psp2Gu15EBlendOperationQ44scee3Psp2Gu14EBlendFunctionT2UiUi(
    int, int, int, unsigned int, unsigned int);
extern void ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(unsigned int, unsigned int, unsigned int);
extern void GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUiUi(Matrix4 *, unsigned int, unsigned int, unsigned int);
extern void GDEMESH_RenderTieMeshImmediate__FP7MATRIX4PC14GDE_Header_PS2UcUibN24(
    Matrix4 *, const void *, unsigned char, unsigned int, int, int, int);
extern void SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(
    GdeHeader *, unsigned int *, unsigned int, int, int, unsigned int,
    float, float, int, float, int);
extern void func_01E6BEA8(Matrix4 *, unsigned int);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(Matrix4 *, const Matrix4 *, const Matrix4 *);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(Matrix4 *, const Matrix4 *, const Matrix3 *);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *, const Matrix4 *, const Vec3 *);
extern void VEC_MakeScaleMat__FP4VEC3N20fff(Vec3 *, Vec3 *, Vec3 *, float, float, float);
extern void VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(Vec3 *, Vec3 *, Vec3 *, float, float, float);
extern void TEXMGR_Soil__Fv(void);
extern void TEXMGR_SetCurrent__FUi(unsigned int);
extern int TEXMGR_GetWidth__FUi(unsigned int);
extern int TEXMGR_GetHeight__FUi(unsigned int);
extern void UTIL_Draw3DTexturedQuad__FP4VEC3P4VEC2T0T1T0T1T0T1Ui(
    Vec3 *, Vec2 *, Vec3 *, Vec2 *, Vec3 *, Vec2 *, Vec3 *, Vec2 *, unsigned int);
extern HudOffset *HUDOFFSET_GetOffset__FUi(unsigned int);
extern void MCPHUD_UpdateViewTransform__FUiP11tHUD_OFFSET(unsigned int, HudOffset *);
extern void MCPFONT_SetColor__FUi(unsigned int);
extern void MCPFONT_FontPrintCenterScaled__FssPCcff(short, short, const char *, float, float);
extern void MCP_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    FontPrintWindowData *, short, short, short, short, unsigned int);
extern void MCP_FontPrintWindowArea__FP20tFontPrintWindowData(FontPrintWindowData *);
}

static inline void CopyMatrix(Matrix4 *out, const Matrix4 *in)
{
    out->front.x = in->front.x;
    out->front.y = in->front.y;
    out->front.z = in->front.z;
    out->front.w = in->front.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static inline void FinishMatrix(Matrix4 *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->front.w = 0.0f;
    matrix->position.w = 1.0f;
}

static inline void SetVector(Vec4 *vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

static inline void MakeRotation(Matrix4 *matrix, const Vec3 &angles)
{
    VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff(
        (Vec3 *)&matrix->right, (Vec3 *)&matrix->up, (Vec3 *)&matrix->front, angles.x, angles.y, angles.z);
    matrix->right.w = matrix->up.w = matrix->front.w = 0.0f;
}

static inline void MakeScale(Matrix4 *matrix, float x, float y, float z)
{
    VEC_MakeScaleMat__FP4VEC3N20fff(
        (Vec3 *)&matrix->right, (Vec3 *)&matrix->up, (Vec3 *)&matrix->front, x, y, z);
    matrix->right.w = matrix->up.w = matrix->front.w = 0.0f;
    SetVector(&matrix->position, 0.0f, 0.0f, 0.0f, 1.0f);
}

static inline void MakeScale3(Matrix3 *matrix, const Vec3 &scale)
{
    VEC_MakeScaleMat__FP4VEC3N20fff(&matrix->right, &matrix->up, &matrix->front, scale.x, scale.y, scale.z);
}

static inline bool ShowPlanetName(void)
{
    return D_01EDE35C && mcptrans_level > 0 && mcptrans_level < 11 &&
           g_planetTextAlpha > 0.0f && mcptrans_level != 5;
}

extern "C" void MCPTRANS_Render__Fv(void)
{
    Vec3 scale;
    Vec4 tint;
    Vec4 ambient;
    DisplayList *dl;
    float offset = 0.0f;
    int i;

    ANIM_SwapJointMatrixBuffers__Fi(-1);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
    LoadIdentity__Q34scee3Psp3Gumv();
    scale = D_01F1E0E8;
    Scale__Q34scee3Psp3GumPC14ScePspFVector3(&scale);
    Translate__Q34scee3Psp3GumPC14ScePspFVector3(&D_01F66EA0);
    RotateY__Q34scee3Psp3Gumf(D_01F66EAC);
    RotateZ__Q34scee3Psp3Gumf(D_01F66EB0);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&D_01F66C80[0]);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&D_01F66C80[1]);

    dl = g_displist;
    memset(&tint, 0, sizeof(tint));
    memset(&ambient, 0, sizeof(ambient));
    ambient.w = offset;
    tint.w = 255.0f;
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 1, &tint, 1);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 2, &ambient, 1);
    UTIL_SetupTextureState__Fv();
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    DepthMask__Q34scee3Psp2Gub(1);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexOffset__Q34scee3Psp2Guff(offset, offset);
    FlushTexTransform__Q34scee3Psp2Guv();
    SYSTEM_SetDepthWrite__Fb(0);
    for (i = 0; i < D_01EDE354; i++) {
        if (D_01EDE350 & (1 << i))
            GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUiUi(&D_01F66C80[i], D_01F66E80[i], 0xFFFFFFFF, 0xFFFFFFFF);
    }
    DepthMask__Q34scee3Psp2Gub(0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    SYSTEM_SetDepthWrite__Fb(1);

    if (D_01F66EF4) {
        Matrix4 current;
        Matrix4 axes;
        Matrix4 lighting;
        Vec3 first;
        Vec3 second;
        float length;
        unsigned int j;

        ANIM_Begin__Fv();
        ANIM_SetAllComponentsDefault__FP16GDE_SkeletonInfo(D_01F66EF4->skeleton);
        ANIM_End__Fv();
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
        LoadIdentity__Q34scee3Psp3Gumv();
        Translate__Q34scee3Psp3GumPC14ScePspFVector3(&D_01F66F00);
        MultMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(&D_01F66F30);
        MultMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(&D_01F66F70);
        Scale__Q34scee3Psp3GumPC14ScePspFVector3(&D_01F66F20);
        UpdateMatrix__Q34scee3Psp3Gumv();
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&current);

        axes = g_identityMatrix;
        lighting = g_identityMatrix;
        first = D_01F1E0F8;
        second = D_01F1E108;
        axes.right.x = first.x;
        axes.up.x = first.y;
        axes.front.x = first.z;
        axes.right.y = second.x;
        axes.up.y = second.y;
        axes.front.y = second.z;
        axes.right.z = 0.0f;
        axes.up.z = 0.0f;
        axes.front.z = 0.0f;
        if (mcptrans_textState == 2) {
            lighting.up.x = 127.0f;
            lighting.up.y = 127.0f;
            lighting.up.z = 127.0f;
            lighting.right.x = 0.0f;
            lighting.right.y = 0.0f;
            lighting.right.z = 0.0f;
            lighting.front.x = 0.0f;
            lighting.front.y = 0.0f;
            lighting.front.z = 0.0f;
        } else {
            lighting.right.x = 127.0f;
            lighting.right.y = 127.0f;
            lighting.right.z = 50.0f;
            lighting.up.x = 50.0f;
            lighting.up.y = 127.0f;
            lighting.up.z = 127.0f;
            lighting.front.x = 0.0f;
            lighting.front.y = 0.0f;
            lighting.front.z = 0.0f;
        }
        lighting.position.x = 32.0f;
        lighting.position.y = 40.0f;
        lighting.position.z = 40.0f;
        lighting.position.w = 127.0f;
        dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 0x15, &axes, 3);
        dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 0x18, &lighting, 4);

        TexScale__Q34scee3Psp2Guff(D_01F66EF4->texture->u_scale, -D_01F66EF4->texture->v_scale);
        scale.x *= 2.0f;
        Color__Q34scee3Psp2GuUi(0x1F1F1F);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
        FlushTexTransform__Q34scee3Psp2Guv();
        length = sqrtf(current.front.x * current.front.x + current.front.y * current.front.y + current.front.z * current.front.z);
        SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4(
            D_01F66EF4, g_pPackedMatrices, 0, 0, 1, 0, 0.0f, 0.0f, 0, 1.0f / length, 0);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);

        switch (mcptrans_textState) {
        case 0:
            D_01F677F0 = D_01EF03A0;
            for (j = 0; j < D_01EF0394; j++)
                func_01E6BEA8(&D_01EF03A0.emitters[j].matrix, D_01EF03A0.emitters[j].bone);
            break;
        case 2:
            g_MCP_FrameSwapColor = 0xFFFFFFFF;
            D_01F67910 = D_01EF04E0;
            for (j = 0; j < D_01EF0398; j++)
                func_01E6BEA8(&D_01EF04E0.emitters[j].matrix, D_01EF04E0.emitters[j].bone);
            break;
        }
    } else if (mcptrans_textState == 1) {
        Matrix4 world;
        Matrix3 size;
        Matrix4 axes;
        Vec3 first;
        Vec3 second;
        Matrix4 lighting;
        unsigned int j;

        world = g_identityMatrix;
        world.position.x = D_01F66F00.x;
        world.position.y = D_01F66F00.y;
        world.position.z = D_01F66F00.z;
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&world, &D_01F66F30, &world);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&world, &D_01F66F70, &world);
        MakeScale3(&size, D_01F66F20);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&world, &world, &size);
        FinishMatrix(&world);

        axes = g_identityMatrix;
        lighting = g_identityMatrix;
        first = D_01F1E0F8;
        second = D_01F1E108;
        axes.right.x = first.x;
        axes.up.x = first.y;
        axes.front.x = first.z;
        axes.right.y = second.x;
        axes.up.y = second.y;
        axes.front.y = second.z;
        axes.right.z = 0.0f;
        axes.up.z = 0.0f;
        axes.front.z = 0.0f;
        lighting.right.x = 127.0f;
        lighting.right.y = 127.0f;
        lighting.right.z = 50.0f;
        lighting.up.x = 50.0f;
        lighting.up.y = 127.0f;
        lighting.up.z = 127.0f;
        lighting.front.x = 0.0f;
        lighting.front.y = 0.0f;
        lighting.front.z = 0.0f;
        lighting.position.x = 32.0f;
        lighting.position.y = 40.0f;
        lighting.position.z = 40.0f;
        lighting.position.w = 127.0f;
        dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 0x15, &axes, 3);
        dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl, 0x18, &lighting, 4);

        if (D_01F66EF0)
            GDEMESH_RenderTieMeshImmediate__FP7MATRIX4PC14GDE_Header_PS2UcUibN24(&world, D_01F66EF0, 0, 0xFFFF, 1, 1, 0);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);
        D_01F67880 = D_01EF0430;
        for (j = 0; j < D_01EF0398; j++) {
            CopyMatrix(&D_01EF0430.emitters[j].matrix, &world);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(
                (Vec3 *)&D_01EF0430.emitters[j].matrix.position, &world, &D_01EF04C0[j]);
        }
    }

    if (D_01F66EB8[mcptrans_level_index] && D_01EDE35C) {
        Vec3 corners[4];
        Vec2 texture[4];
        Vec3 size;
        float width;
        float height;

        TexScale__Q34scee3Psp2Guff(64.0f, 64.0f);
        TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
        TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(1, 1);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(11);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(12);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(13);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(14);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(0);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
        Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(5);
        TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
        DepthOffset__Q34scee3Psp2Gui(0);
        DepthMask__Q34scee3Psp2Gub(0);
        Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
        Color__Q34scee3Psp2GuUi(0xFFFFFFFF);
        TEXMGR_Soil__Fv();
        TEXMGR_SetCurrent__FUi(D_01F66EB8[mcptrans_level_index]);
        width = TEXMGR_GetWidth__FUi(D_01F66EB8[mcptrans_level_index]) / 128.0f;
        height = TEXMGR_GetHeight__FUi(D_01F66EB8[mcptrans_level_index]) / 128.0f;
        TexScale__Q34scee3Psp2Guff(256.0f, 256.0f);
        Material__Q34scee3Psp2GuUiUi(7, 0xFFFFFFFF);

        texture[0].u = 0.0f;
        texture[0].v = 0.0f;
        corners[0].x = -1.0f;
        corners[0].y = 1.0f;
        corners[0].z = 0.0f;
        texture[1].u = 0.0f;
        texture[1].v = 1.0f;
        corners[1].x = -1.0f;
        corners[1].y = -1.0f;
        corners[1].z = 0.0f;
        texture[2].u = 1.0f;
        texture[2].v = 0.0f;
        corners[2].x = 1.0f;
        corners[2].y = 1.0f;
        corners[2].z = 0.0f;
        texture[3].u = 1.0f;
        texture[3].v = 1.0f;
        corners[3].x = 1.0f;
        corners[3].y = -1.0f;
        corners[3].z = 0.0f;
        MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
        LoadIdentity__Q34scee3Psp3Gumv();
        Translate__Q34scee3Psp3GumPC14ScePspFVector3(&D_01F66FB0);
        size = D_01F66FC0;
        size.x *= width;
        size.y *= height;
        Scale__Q34scee3Psp3GumPC14ScePspFVector3(&size);
        UpdateMatrix__Q34scee3Psp3Gumv();
        SYSTEM_SetDepthTestMode__FbUi(1, 2);
        UTIL_Draw3DTexturedQuad__FP4VEC3P4VEC2T0T1T0T1T0T1Ui(
            &corners[0], &texture[0], &corners[1], &texture[1],
            &corners[3], &texture[3], &corners[2], &texture[2], 0xFFFFFFFF);
    }

    if (mcptrans_textState == 2 && !g_bSkyboardInSpace) {
        unsigned int j;

        for (j = 0; j < 6; j++) {
            unsigned int side = j & 1;
            Matrix4 world = g_identityMatrix;
            Matrix4 rotation = g_identityMatrix;
            Matrix4 result = g_identityMatrix;

            MakeRotation(&rotation, D_01EF0610);
            MakeScale(&world, D_01EF05FC, D_01EF05FC, D_01EF05FC);
            world.position = D_01EF0600;
            world.position.z += j * 100.0f - D_01EF0370;
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&result, &rotation, &world);
            GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUiUi(&result, D_01F66EF8[side], 0xFFFFFFFF, 0xFFFFFFFF);
        }
    }

    Color__Q34scee3Psp2GuUi(0xFFFFFFFF);
    BlendFunc__Q34scee3Psp2GuQ44scee3Psp2Gu15EBlendOperationQ44scee3Psp2Gu14EBlendFunctionT2UiUi(0, 2, 3, 0, 0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(11);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(12);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(13);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(14);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(0);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(17);
    ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(1, 0xFFFFFFFF, 0xFFFFFFFF);
    TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(1, 1);
    TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
    TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(0, 0);
    TexScale__Q34scee3Psp2Guff(16.0f, 16.0f);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(5);

    if (ShowPlanetName()) {
        MCPHUD_UpdateViewTransform__FUiP11tHUD_OFFSET(0, HUDOFFSET_GetOffset__FUi(9));
        MCPFONT_SetColor__FUi(((int)(g_planetTextAlpha * 0.75f) << 24) | 0xFFFFFF);
        MCPFONT_FontPrintCenterScaled__FssPCcff(360, 360, MCPTRANS_planetNames[mcptrans_level], 1.3f, 1.4f);
    }

    if (mcptrans_textState == 3) {
        FontPrintWindowData window;

        MCP_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window, 0x100, 0xD0, 0x1D4, 0x192, 0xD0100000);
        window.field20 = 0x8D;
        window.text = D_01F66FE8;
        window.pad_x = 15;
        window.pad_y = 15;
        MCP_FontPrintWindowArea__FP20tFontPrintWindowData(&window);
    }

    if (mcptrans_shutdown_sound)
        mcptrans_shutdown_sound->position = D_01F66F00;
}
