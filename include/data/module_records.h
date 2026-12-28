/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    s32 handle_plus_one;
    s32 state;
    u32 id;
} FileRequestSlot;

typedef struct {
    char *unk_00;
    s32 *unk_04;
} LazyPointerPair;

typedef struct {
    f32 seconds;
    u32 unk_04;
} FrameStep;
