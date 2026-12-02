/* USA LEVEL_16.REL at 0x120F88. Finds a tagged archive entry and initializes the preview when present.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 352 of 348 bytes with 84 differing words. First difference at +0xC.
 * Recover the original archive-search inline and the matrix-copy helper.
 */

typedef struct {
    unsigned char pad[0x24];
    unsigned int tag;
    void *resource;
    unsigned char tail[0x18];
} ArchiveEntry;

typedef struct {
    unsigned char pad[0x34];
    ArchiveEntry *entries;
    unsigned int count;
} Archive;

typedef struct {
    unsigned char pad[0x5C];
    float matrix[16];
    float value_9c;
    unsigned int tint;
    float value_a4;
    unsigned char state;
    unsigned char pad_a9;
    unsigned short counter;
    void *resource;
} Preview;

extern Archive *D_001B48A0;
extern float D_001CCC80[16];
extern float D_001BC040;
extern float D_001BC03C;

static __inline__ ArchiveEntry *find_entry(Archive *archive, unsigned int tag)
{
    unsigned int i;
    for (i = 0; i < archive->count; ++i) {
        if (archive->entries[i].tag == tag)
            return &archive->entries[i];
    }
    return 0;
}

int func_120F88(Preview *preview)
{
    ArchiveEntry *entry = find_entry(D_001B48A0, 0xB1FBDE2Du);
    float *matrix = preview->matrix;
    const float *src = D_001CCC80;

    if (!entry)
        return 0;

    preview->resource = entry->resource;
    preview->counter = 0;
    preview->state = 0;
    preview->value_9c = 0.0f;
    matrix[8] = src[8];
    matrix[9] = src[9];
    matrix[10] = src[10];
    matrix[11] = src[11];
    matrix[0] = src[0];
    matrix[1] = src[1];
    matrix[2] = src[2];
    matrix[3] = src[3];
    matrix[4] = src[4];
    matrix[5] = src[5];
    matrix[6] = src[6];
    matrix[7] = src[7];
    matrix[12] = src[12];
    matrix[13] = src[13];
    matrix[14] = src[14];
    matrix[15] = src[15];
    matrix[10] = 1.0f;
    matrix[14] = -0.1f;
    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[12] = 0.0f;
    matrix[13] = D_001BC040;
    preview->tint = 0x00FFFFFFu;
    preview->value_a4 = D_001BC03C;
    return 1;
}
