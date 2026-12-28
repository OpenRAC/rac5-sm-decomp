/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    s32 slot;
    void *handler;
} KernelCallEntry;

typedef struct {
    s32 arena;
    s32 unk_04[9];
} AllocatorInfo;

typedef struct {
    Vec3 axis;
    u8 unk_0C[140];
} TransitionAxisBlock;

typedef struct {
    Vec3 axis;
    u8 unk_0C[844];
} DreamAxisBlock;

typedef struct {
    Vec4 tint;
    u8 unk_10[568];
} MeshTintBlock;

typedef struct {
    u32 flags;
    void *matrix;
    f32 offset[2];
    f32 scale[2];
    u8 color[4];
    u8 unk_1C[124];
} MaterialBlock;

typedef struct {
    s32 whence[3];
    u8 unk_0C[164];
} SeekModeBlock;

typedef struct {
    u32 signature[203];
    u8 unk_32C[140];
} ParticleSignatureBlock;

typedef struct {
    u32 signature[2];
    u8 unk_08[136];
} TransitionSignatureBlock;

typedef struct {
    s32 sector;
    s32 sectors;
    void *buffer;
    u8 mode[3];
    u8 unk_0F;
    void *interrupt_data;
    s32 *position;
    u8 unk_18[4072];
} DiscReadStorage;

typedef struct {
    u8 unk_00[36];
    s32 bound;
} DiscCommandClient;

typedef struct {
    DiscCommandClient client;
    u8 unk_28[8];
} DiscNormalClientStorage;

typedef struct {
    u32 overflows[2];
    s32 interrupt_id;
    s32 serial;
    s32 used;
    void *free_list;
} TimerStatePrefix;

typedef struct {
    void *head;
    s32 active;
    u8 unk_08[8];
} TimerStateTail;

typedef struct {
    KernelCallEntry calls[8];
    u8 unk_40[624];
} TlbCallStorage;

typedef struct {
    s8 identifier[14];
    u8 unk_0E[750];
} SystemIdentifierStorage;

typedef struct {
    u32 command[4];
    u8 unk_10[16];
} SifInterruptPacketStorage;

typedef struct {
    TimerStatePrefix counters;
    TimerStateTail queue;
} TimerState;

typedef struct {
    u32 unk_00[2];
    char strings[2616];
} BootStringPoolBlock;

typedef struct {
    void *targets_00[18];
    u8 pad_48[8];
} BootDispatchMemcardEnterState;

typedef struct {
    void *targets_00[23];
    u8 pad_5C[4];
} BootDispatchMemcardUpdate;

typedef struct {
    void *targets_00[15];
    u8 pad_3C[4];
    char trailing_strings[136];
} BootDispatchMemcardProcessRequests;

typedef struct {
    void *targets_00[21];
    u8 pad_54[12];
    char trailing_strings[136];
} BootDispatchParseCommandLine;

typedef struct {
    void *targets_00[6];
    u8 pad_18[8];
    void *targets_20[6];
    u8 pad_38[8];
    void *targets_40[6];
    u8 pad_58[8];
} BootDispatchTransitionFrame;

typedef struct {
    void *targets_00[11];
    u8 pad_2C[4];
    char trailing_strings[152];
} BootDispatchStartLevelTransition;

typedef struct {
    void *targets_00[21];
    u8 pad_54[4];
} BootDispatchMcptransInitState;

typedef struct {
    void *targets_00[29];
    u8 pad_74[12];
    char trailing_strings[136];
} BootDispatchPixelModeToPsm;

typedef struct {
    void *targets_00[47];
    u8 pad_BC[4];
} BootDispatchExecuteCfaInsn;

typedef struct {
    void *targets_00[5];
    u8 pad_14[4];
} BootDispatchModuleRelocation;

typedef struct {
    u32 unk_00[9];
    u8 pad_24[12];
    void *targets_30[121];
    u8 pad_214[12];
    void *targets_220[5];
    u8 pad_234[12];
    void *targets_240[78];
    u8 pad_378[8];
    void *targets_380[59];
    u8 pad_46C[4];
} BootDispatchSvfscanf;

typedef struct {
    void *targets_00[35];
    u8 pad_8C[4];
} BootDispatchVfprintf;

typedef struct {
    void *targets_00[25];
    u8 pad_64[4];
} BootDispatchFileReply;

typedef struct {
    void *targets_00[46];
    u8 pad_B8[8];
} BootDispatchTable46;
