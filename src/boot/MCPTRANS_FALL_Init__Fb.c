/* RAC5 role
 * Symbol: MCPTRANS_FALL_Init__Fb
 * Name: MCPTRANS_FALL_Init
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Finds the skin file 0x3A30E1A1 in the global archive and loads
 *   it when it is present. When the argument is set, also registers the streak
 *   particle system and keeps its handle. Then copies the start vector
 *   D_01EF0720 to D_01F67D10.
 * Evidence: The boot symbol table names this address.
 *   GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE and
 *   LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2 find and
 *   prepare the model, whose address goes to D_01F67D08, the model that
 *   MCPTRANS_FALL_Render__Fv draws.
 * Scope: SCUS_976.15, BOOT 0x01E6CE40, one placement
 */

/* USA boot 0x01E6CE40, 148 bytes. */
typedef struct {
    float x;
    float y;
    float z;
} tVec3;

extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int, int);
extern int LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(void *, void *);
extern int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int);
extern void *D_01F67D08;
extern tVec3 D_01F67D10;
extern tVec3 D_01EF0720;
extern unsigned int D_01F69E14;
extern int D_01EF07A4;

void MCPTRANS_FALL_Init__Fb(int create) {
    void *asset = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x3A30E1A1, 5);

    if (asset != 0)
        LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(asset, &D_01F67D08);
    if (create != 0) {
        int *slot = &D_01EF07A4;

        *slot = GCSPAR_StreckRegisterParticleSystem__FUi((D_01F69E14 << 16) | 0x800030C1);
    }
    D_01F67D10 = D_01EF0720;
}
