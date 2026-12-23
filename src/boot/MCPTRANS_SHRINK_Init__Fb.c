/* RAC5 role
 * Symbol: MCPTRANS_SHRINK_Init__Fb
 * Name: MCPTRANS_SHRINK_Init
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Finds the skin file 0x1545A13A in the global archive and loads
 *   it when it is present. When the argument is set, also registers the
 *   particle systems of the shrink beam. Then clears one state byte of the
 *   transition.
 * Evidence: The boot symbol table names this address.
 *   GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE and
 *   LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2 find and
 *   prepare the model. ShrinkBeam_RegisterSystems__Fv registers the systems.
 * Scope: SCUS_976.15, BOOT 0x01E6C3C0, one placement
 */

/* USA boot 0x01E6C3C0, 92 bytes. */
extern void *mcptrans_shrink_gde;
extern unsigned char mcptrans_shrink_flag6F4;
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int, int);
extern int LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(void *, void *);
extern int ShrinkBeam_RegisterSystems__Fv(void);

void MCPTRANS_SHRINK_Init__Fb(int create) {
    void *asset = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(0x1545A13A, 5);

    if (asset != 0)
        LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(asset,
                                                                         &mcptrans_shrink_gde);
    if (create != 0)
        ShrinkBeam_RegisterSystems__Fv();
    mcptrans_shrink_flag6F4 = 0;
}
