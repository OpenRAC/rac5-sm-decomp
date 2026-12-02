typedef struct WadLocationID WadLocationID;
typedef int WAD_ASSET_TYPE;

struct WAD_FILE_HEADER;
struct WAD_FILE_SOUND_BLOCK;

typedef struct WAD_FILE_HEADER *(*WadFindAsset)(
    WadLocationID *found_at, unsigned int signature, WAD_ASSET_TYPE type,
    WadLocationID location);

extern struct WAD_FILE_HEADER *func_1079D8(
    WadLocationID *found_at, unsigned int signature, WAD_ASSET_TYPE type,
    WadLocationID location);
extern struct WAD_FILE_SOUND_BLOCK *
SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int signature, WadFindAsset find);

struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature)
{
    return SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
        signature, func_1079D8);
}
