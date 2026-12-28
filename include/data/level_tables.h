/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u32 entry_size;
    u32 entry_count;
} LevelPoolSpec;

typedef struct {
    f32 x;
    f32 y;
    f32 scale;
    f32 offset;
    u8 rotate;
    u8 pad_11[3];
} SoundPreviewVariant;

typedef struct {
    SoundPreviewVariant variants[2];
} SoundPreviewSet;

typedef struct {
    char *formats[2];
} ItemFormatPair;
