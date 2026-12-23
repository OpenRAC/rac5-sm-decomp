/* RAC5 role
 * Symbol: MCPTRANS_DREAM_Init__Fb
 * Name: MCPTRANS_DREAM_Init
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Finds the skin file 0x3A30E1A1 in the global archive and loads
 *   it when it is present. When the argument is set, also registers the streak
 *   particle system and keeps its handle. Then clears the byte D_01EF07F0.
 * Evidence: The boot symbol table names this address.
 *   GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE and
 *   LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2 find and
 *   prepare the model, whose address goes to D_01F67DA0. The meaning of
 *   D_01EF07F0 is open.
 * Scope: SCUS_976.15, BOOT 0x01E6D870, one placement
 */

/* USA boot 0x01E6D870, 116 bytes. */
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int, int);
extern int LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(void *, void *);
extern int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int);
extern void *D_01F67DA0;
extern unsigned int D_01F69E14;
extern int D_01EF084C;
extern unsigned char D_01EF07F0;

void MCPTRANS_DREAM_Init__Fb(int create) {
    void *asset = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x3A30E1A1, 5);

    if (asset != 0)
        LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(asset, &D_01F67DA0);
    if (create != 0) {
        int *slot = &D_01EF084C;

        *slot = GCSPAR_StreckRegisterParticleSystem__FUi((D_01F69E14 << 16) | 0x800030C1);
    }
    D_01EF07F0 = 0;
}
