/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    s32 slot;
    void *handler;
} KernelCallEntry;

typedef struct {
    s32 arena;
    s32 unk_04[9];
} AllocatorInfo;

typedef struct {
    s32 cell[4];
} LanguageGridRow;

typedef struct {
    u8 pixel[64];
} BinkPattern;

typedef struct {
    s32 scale[64];
} BinkQuantizer;

typedef struct {
    Matrix identity;
    u8 unk_40[8];
} IdentityMatrixBlock;

typedef struct {
    Vec3 up;
    u8 unk_0C[132];
} UpVectorBlock;

typedef struct {
    Vec3 vector;
    u8 unk_0C[4];
} SoundVectorBlock;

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
    void *entries;
    u8 unk_04[36];
} DiscEntryStorage;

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
