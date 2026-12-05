typedef struct WAD_HEADER WAD_HEADER;
typedef struct WAD_FILE_HEADER WAD_FILE_HEADER;

extern WAD_HEADER *D_00206E8C;
extern WAD_FILE_HEADER *func_129E78(unsigned int signature, int type, WAD_HEADER *bank);
extern WAD_FILE_HEADER *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(
    unsigned int signature, int type);
