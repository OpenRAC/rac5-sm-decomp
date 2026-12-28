/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    Vec3 center;
    u8 unk_0C[8];
} SpiralAnchor;

typedef struct {
    Vec3 radii;
    u8 unk_0C[4];
} SpiralRadii;

typedef struct {
    f32 value;
    u8 unk_04[8];
} FloatWithTail;

typedef struct {
    f32 height;
    u8 unk_04[12];
} SpiralHeight;

typedef struct {
    void *sound;
} SoundLink;

typedef struct {
    f32 start_min;
    f32 start_max;
    f32 brightness_min;
    f32 brightness_max;
    f32 length_min;
    f32 length_max;
    u32 color;
    f32 life;
    f32 fade;
    f32 speed;
    f32 opacity;
} StreckParameters;

typedef struct {
    Vec3 position;
    Vec3 spread;
    Vec3 direction;
    f32 speed_min;
    f32 speed_max;
    f32 size_min;
    f32 size_max;
    f32 ratio_min;
    f32 ratio_max;
    u32 color_from;
    u32 color_to;
    u32 glow_from;
    u32 glow_to;
    f32 life_min;
    f32 life_max;
    s32 interval;
    u32 amount;
    s32 countdown;
    f32 spin_min;
    f32 spin_max;
    Matrix *joint;
    f32 unk_6C;
} TransitionEnginePart;

typedef struct {
    Vec3 position;
    Vec3 spread;
    Vec3 direction;
    f32 speed_min;
    f32 speed_max;
    f32 size_min;
    f32 size_max;
    f32 size_end_min;
    f32 size_end_max;
    u32 color_from;
    u32 color_to;
    u32 color_end_from;
    u32 color_end_to;
    f32 life_min;
    f32 life_max;
    s32 interval;
    u32 amount;
    s32 countdown;
    f32 spin_min;
    f32 spin_max;
    Matrix *joint;
    f32 pull;
    f32 bounce;
    u8 unk_74[12];
} ShipEnginePart;

typedef struct {
    ShipEnginePart engines[6];
    u8 unk_300[8];
} ShipExhaustData;

typedef struct {
    TransitionEnginePart engines[2];
    u8 unk_E0[8];
} TransitionExhaustData;

typedef struct {
    Vec3 motion;
    u8 unk_0C[32];
} StreckMotion;

typedef struct {
    f32 scale_u;
    f32 scale_v;
    f32 offset_u;
    f32 offset_v;
} GuTextureTransform;

typedef struct {
    Matrix screen;
    u8 unk_40[4];
} GuScreenMatrix;

typedef struct {
    u32 words[4];
} GifPacket;

typedef struct {
    void *program;
} MicrocodeEntry;

typedef struct {
    void *buffer;
} BufferPointer;

typedef struct {
    GifPacket tag;
    u8 unk_10[8];
} QuadTagData;

typedef struct {
    Matrix *transform;
    u8 unk_04[44];
} LightTransformData;

typedef struct {
    void *planes;
    u8 unk_04[24];
} ClipPlaneData;

typedef struct {
    Matrix *matrices;
} BoneMatrixPointer;

typedef struct {
    u8 unk_00[8];
} HudOffsetEntry;

typedef struct {
    HudOffsetEntry elements[10];
} HudOffsetRow;

typedef struct {
    u16 value;
    u8 unk_02[2];
} AsciiSpecialEntry;

typedef struct {
    u16 base;
    u16 first;
} AsciiRangeEntry;

typedef struct {
    u32 low;
    s32 high;
} SystemTimeWords;

typedef struct {
    SystemTimeWords previous;
    u8 unk_08[20];
} FrameTimeData;

typedef struct {
    s32 word[64];
} TextureWordRow;

typedef struct {
    s32 word[128];
} TextureNibbleWordRow;

typedef struct {
    u32 base;
    u32 depth_address;
    u16 width;
    u16 height;
} BootRenderTarget;

typedef struct {
    BootRenderTarget target;
    u8 unk_0C[16];
} BackBufferData;

typedef struct {
    BootRenderTarget *target;
} RenderTargetPointer;

typedef struct {
    GifPacket tag;
    u8 unk_10[20];
} RegisterTagData;

typedef struct {
    s32 *words;
} SoundBatchPointer;

typedef struct {
    u32 function;
    u8 unk_04[4];
    s32 argument;
} SoundCallbackEntry;

typedef struct {
    SoundCallbackEntry *callbacks;
} SoundCallbackPointer;

typedef struct {
    SoundCallbackEntry callback;
    u8 unk_0C[8];
} SoundLoadData;

typedef struct {
    char *name;
    void *vtable;
} BuiltinTypeInfo;

typedef struct {
    u32 id;
    void *module;
    u32 check;
} LoadedModuleRecord;

typedef struct {
    u32 count;
    u32 count_check;
    LoadedModuleRecord records[1024];
} LoadedModuleRegistry;

typedef struct {
    void *head;
    u8 unk_04[56];
} DllListData;

typedef struct {
    void *channel;
} DmaChannelAddress;

typedef struct {
    s32 suspend;
    u8 unk_04[48];
} PadSuspendData;

typedef struct {
    u32 open_io;
    u8 unk_04[28];
} BinkIoOverride;

typedef struct {
    u8 *codes;
} BinkCodeTable;

typedef struct {
    u32 **results;
} RadResultList;

typedef struct {
    u32 *sizes;
} RadSizeList;

typedef struct {
    s32 *table;
} YuvTablePointer;

typedef struct {
    s32 **rows;
} YuvRowPointer;

typedef struct {
    u8 *dest;
    u8 *dest_next;
    u8 *luma;
    u8 *luma_next;
    u8 *cb;
    u8 *cr;
    u8 *alpha;
    u8 *alpha_next;
    s32 pitch;
    u8 *dest_start;
    u8 unk_28[24];
} YuvBlitState;

typedef struct {
    s32 contribution[256];
} YuvChromaRow;

typedef struct {
    s32 shift;
    u8 unk_04[4];
} YuvChannelShift;

typedef struct {
    u32 pixel_bytes;
    u32 even_shift;
    u32 even_blocks;
    u32 odd_shift;
    u32 odd_blocks;
    u32 single_row;
    u32 edge_columns;
    u8 unk_1C[4];
} YuvBlitFormat;

typedef struct {
    u8 *samples;
} RadAudioBuffer;
