/* RAC5 role
 * Symbol: func_0EE2E0
 * Name: LOADER_FindAssetsBySignature
 * Kind: recovered
 * Subsystem: Asset loading / Archives
 * Confidence: high
 * Behavior: Looks up an asset by signature and type in the archive of the
 *   current level and, when it is not there, in the global archive. Returns
 *   the asset or null.
 * Evidence: The boot program contains the same routine under the symbol
 *   LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE. func_0EDCF8 searches
 *   one archive header, here the one at D_0015B80C.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0EE2E0, LEVEL_21.REL + 0x0EE2E0; 20
 *   complete USA placements share this behavior
 */

/* USA LEVEL_15/LEVEL_21:0x0EE2E0 (76 bytes), LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE.
 * Placement adaptation of the accepted frontend LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE.c.
 */
extern void *D_0015B80C;
extern void *func_0EDCF8(unsigned int signature, int type, void *header);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

void *func_0EE2E0(unsigned int signature, int type)
{
    void *asset = func_0EDCF8(signature, type, D_0015B80C);

    if (asset != 0) {
        return asset;
    }
    return GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
}
