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
