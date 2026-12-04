/* Resolve the sound asset through the location-aware WAD lookup, then
 * initialize its sound block when its file version is supported. */
typedef struct {
    unsigned int id;
    char _04[0x0C];
    unsigned int flags;
    char _14[0x10];
    int cleared;
} WAD_FILE_SOUND_BLOCK;

typedef struct WAD_FILE_HEADER {
    char _00[0x78];
    int state;
    char _7C[0x44];
    float version;
    WAD_FILE_SOUND_BLOCK block;
} WAD_FILE_HEADER;

/* The lookup stores a single location word through its first parameter. */
typedef int WadLocationID;

typedef void *(*WadLookup)(int *, unsigned int, int, int);

void *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int id, WadLookup find) {
    WadLocationID location;
    WAD_FILE_HEADER *header;
    WAD_FILE_SOUND_BLOCK *block;

    block = 0;
    header = find(&location, id, 4, 0);
    if (header != 0 && header->version == 2.0f) {
        block = &header->block;
        block->cleared = 0;
        if (header->state != 1) {
            header->block.id = id;
            header->state = 1;
            block->flags |= 2;
        }
    }
    return block;
}
