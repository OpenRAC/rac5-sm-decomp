/* USA LEVEL_01.REL [0x12A508, 0x12A598), sound WAD lookup callback.
 * The pinned GNU EE route with -O2 -G0 reproduces all 144 bytes at the
 * reference placement.
 * Other placements need different data and local lookup bindings. Reopen
 * when the strict resolver can verify both roles at all twenty placements
 * and the producer declarations agree with the boot callback ABI.
 */

typedef struct WAD_HEADER WAD_HEADER;
typedef struct WAD_FILE_HEADER WAD_FILE_HEADER;

extern WAD_HEADER *D_00206E8C;
extern WAD_FILE_HEADER *func_129E78(unsigned int signature, int type, WAD_HEADER *bank);
extern WAD_FILE_HEADER *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(
    unsigned int signature, int type);

WAD_FILE_HEADER *func_12A508(int *location, unsigned int signature, int type, int preferred_location)
{
    WAD_FILE_HEADER *asset = 0;

    if (preferred_location == 0 || preferred_location == 4) {
        asset = func_129E78(signature, type, D_00206E8C);
        preferred_location = 4;
    }
    if (asset != 0) {
        *location = preferred_location;
    } else {
        asset = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
        preferred_location = 1;
        if (asset != 0)
            *location = preferred_location;
    }
    return asset;
}
