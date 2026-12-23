/* RAC5 role
 * Symbol: MCPTRANS_Init__Fb
 * Name: MCPTRANS_Init
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Loads the models of the transition screen: every model of type 1
 *   with an identity matrix, two skinned characters, the ship mesh and two
 *   further parts. Resets the landing and flag bytes and the transition state.
 *   When effects are requested it also loads the eleven numbered textures,
 *   registers the exhaust and streak particle systems and the font textures.
 *   Finally it creates and starts the positional sound of the chosen
 *   transition with its volume, or clears the sound pointer when there is
 *   none.
 * Evidence: The boot symbol table names this address. MCPTRANS_Fade_Init__Fv
 *   and MCPTRANS_InitState__Fb belong to the same screen, the
 *   RegisterParticleSystem callees name the ship, Clank and skyboard exhausts,
 *   and mcptrans_textState selects one of two sound signatures. Which
 *   characters the two skins are is not established.
 * Scope: SCUS_976.15, BOOT 0x01E69AF8, one placement
 */

/* USA boot 0x01E69AF8, 1148 bytes. */
typedef struct WadFileHeader WadFileHeader;
typedef struct GdeHeader GdeHeader;
typedef struct GdeSound GdeSound;
typedef struct SND_Positional SND_Positional;

typedef struct {
    float values[16];
} Matrix4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern int D_01EF0374;
extern int D_01EF0378;
extern Matrix4 D_01F66C80[];
extern unsigned int D_01F66E80[];
extern unsigned int D_01F66EB8[];
extern GdeHeader *D_01F66EE8;
extern GdeHeader *D_01F66EEC;
extern void *D_01F66EF0;
extern unsigned int D_01F66EF8[2];
extern const unsigned int D_01F1E118[2];
extern const Vec3 D_01F1E0D8;
extern const Matrix4 g_identityMatrix;
extern unsigned char D_01EDE354;
extern unsigned char D_01EDE35C;
extern unsigned char mcptrans_landing;
extern unsigned int g_ParticleTextureHandlesInternal[];
extern int D_01EF0390;
extern int D_01EF0380;
extern int D_01EF0384;
extern int D_01EF0388;
extern struct {
    int handle;
} D_01EF05C4;
extern int mcptrans_level;
extern int mcptrans_textState;
extern SND_Positional *mcptrans_shutdown_sound;
extern unsigned int g_mcpFrameCount;

extern void MCPTRANS_Fade_Init__Fv(void);
extern WadFileHeader *GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(int);
extern WadFileHeader *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int, int);
extern WadFileHeader *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int, int);
extern WadFileHeader *WAD_NextAssetByType__FP15WAD_FILE_HEADER(WadFileHeader *);
extern unsigned int LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(WadFileHeader *, int);
extern int LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(WadFileHeader *, GdeHeader **);
extern void *GDEMESH_GetMesh__FUi(unsigned int);
extern unsigned int TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(WadFileHeader *);
extern void MCPTRANS_InitState__Fb(int);
extern int RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int, int, int, int, int, int);
extern int ClankTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int, int, int, int, int, int);
extern int SkyboardTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int, int, int, int, int, int);
extern int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int);
extern void MCPFONT_RegisterFontTextures__Fv(void);
extern SND_Positional *SND_CreatePositionalSound__FPP14SND_Positional(SND_Positional **);
extern GdeSound *GLOBALWAD_FindSound__FUi(unsigned int);
extern void SND_ConstructPositionalSound__FP14SND_PositionalP9GDE_SoundPP14SND_PositionalPC4VEC3bT4ffffffUc(
    SND_Positional *, GdeSound *, SND_Positional **, const Vec3 *, int, int,
    float, float, float, float, float, float, unsigned char);
extern int SND_PlayPositionalSound__FP14SND_PositionalUi(SND_Positional *, unsigned int);

static inline void reset_matrix(Matrix4 *out)
{
    out->values[8] = g_identityMatrix.values[8];
    out->values[9] = g_identityMatrix.values[9];
    out->values[10] = g_identityMatrix.values[10];
    out->values[11] = g_identityMatrix.values[11];
    out->values[0] = g_identityMatrix.values[0];
    out->values[1] = g_identityMatrix.values[1];
    out->values[2] = g_identityMatrix.values[2];
    out->values[3] = g_identityMatrix.values[3];
    out->values[4] = g_identityMatrix.values[4];
    out->values[5] = g_identityMatrix.values[5];
    out->values[6] = g_identityMatrix.values[6];
    out->values[7] = g_identityMatrix.values[7];
    out->values[12] = g_identityMatrix.values[12];
    out->values[13] = g_identityMatrix.values[13];
    out->values[14] = g_identityMatrix.values[14];
    out->values[15] = g_identityMatrix.values[15];
}

void MCPTRANS_Init__Fb(int load_effects)
{
    WadFileHeader *asset;
    WadFileHeader *model;
    WadFileHeader *ship;
    WadFileHeader *board;
    WadFileHeader *part;
    WadFileHeader *texture;
    unsigned int count = 0;
    unsigned int i;
    int scene;

    D_01EF0374 = -1;
    D_01EF0378 = 0;
    MCPTRANS_Fade_Init__Fv();
    for (asset = GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(1); asset;
         asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset)) {
        reset_matrix(&D_01F66C80[count]);
        D_01F66E80[count] = LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(asset, 1);
        ++count;
    }
    D_01EDE354 = count;

    model = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x4F86AFEF, 5);
    if (model)
        LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(model, &D_01F66EE8);

    ship = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x46A8E55C, 5);
    if (ship)
        D_01F66EF0 = GDEMESH_GetMesh__FUi(LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(ship, 0));

    board = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x269CCFC9, 5);
    if (board)
        LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(board, &D_01F66EEC);

    for (i = 0; i < 2; ++i) {
        part = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(D_01F1E118[i], 5);
        if (ship)
            D_01F66EF8[i] = LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(part, 1);
    }

    D_01EDE35C = 0;
    mcptrans_landing = 0;
    MCPTRANS_InitState__Fb(load_effects);
    if (load_effects) {
        for (i = 0; i < 11; ++i) {
            texture = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(9000 + i, 8);
            if (texture)
                D_01F66EB8[i] = TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(texture);
        }
        D_01EF0380 = RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            g_ParticleTextureHandlesInternal[D_01EF0390], 24, 0, 1, 0, 1);
        D_01EF05C4.handle = GCSPAR_StreckRegisterParticleSystem__FUi((g_ParticleTextureHandlesInternal[163] << 16) | 0x800030C1U);
        D_01EF0384 = ClankTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            g_ParticleTextureHandlesInternal[D_01EF0390], 24, 0, 1, 0, 1);
        D_01EF0388 = SkyboardTransExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            g_ParticleTextureHandlesInternal[D_01EF0390], 24, 0, 1, 0, 1);
        MCPFONT_RegisterFontTextures__Fv();
    }

    scene = mcptrans_textState;
    if (mcptrans_level == 0)
        scene = -1;
    if (scene < 3) {
        if (scene >= 0)
            SND_CreatePositionalSound__FPP14SND_Positional(&mcptrans_shutdown_sound);
        else
            mcptrans_shutdown_sound = 0;
    } else {
        mcptrans_shutdown_sound = 0;
    }

    if (mcptrans_shutdown_sound) {
        float volume = 1.0f;
        GdeSound *sound;

        switch (mcptrans_textState) {
        case 0:
            volume = 1.5f;
            sound = GLOBALWAD_FindSound__FUi(0x677A5173);
            break;
        case 1:
            volume = 0.8f;
            sound = GLOBALWAD_FindSound__FUi(0x677A5173);
            break;
        case 2:
            sound = GLOBALWAD_FindSound__FUi(0x7405A89A);
            break;
        default:
            sound = 0;
            break;
        }
        {
            Vec3 position = D_01F1E0D8;

            SND_ConstructPositionalSound__FP14SND_PositionalP9GDE_SoundPP14SND_PositionalPC4VEC3bT4ffffffUc(
                mcptrans_shutdown_sound, sound, &mcptrans_shutdown_sound, &position, 1, 0,
                2.0f, 0.75f, 0.01f, 22.0f, 1.0f, volume, 0);
        }
        SND_PlayPositionalSound__FP14SND_PositionalUi(mcptrans_shutdown_sound, g_mcpFrameCount);
    }
}
