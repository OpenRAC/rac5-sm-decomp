/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    char names[120];
} ResourceNames;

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

typedef struct {
    void *entries[43];
    u8 unk_AC[4];
} SelectionPointers;

typedef struct {
    s32 unk_00;
    void *links;
    u8 unk_08[24];
    s32 state;
    u8 unk_24[24];
    u8 slot_count;
    u8 unk_3D[3];
    s32 unk_40;
    u8 unk_44[4];
} AtomSettings;

typedef struct {
    s32 key;
    s32 first_bit;
    s32 second_bit;
    s32 byte_index;
    s32 field_10;
} UnlockConditionEntry;

typedef struct {
    s32 text_id;
    s32 unk_04;
    s32 help_id;
} UnlockCue;

typedef struct {
    u32 length;
    u32 cie_id;
    u8 unk_08[4];
} FrameInfoPrefix;

typedef struct {
    u32 length;
    u32 cie_id;
    u8 unk_08[152];
} ModuleFrameGroup;

typedef struct {
    f32 offsets[5];
    u8 unk_14[124];
} LedgeReachStorage;

typedef struct {
    f32 values[5];
    u8 unk_14[252];
} PoseBlendStorage;

typedef struct {
    Vec3 position;
    u8 unk_0C[260];
} UpgradePositionStorage;

typedef struct {
    f32 spring[3];
    u8 unk_0C[156];
} BerrySpringStorage;

typedef struct {
    u32 hashes[6];
    u8 unk_18[504];
} LevelSoundHashStorage;

typedef struct {
    u32 thresholds[12];
    u8 unk_30[240];
} CounterThresholdStorage;

typedef struct {
    KeyValuePair entries[5];
    u8 unk_28[464];
} RecordLookupStorage;

typedef struct {
    u8 counts[6];
    u8 unk_06[122];
} TrailSegmentStorage;

typedef struct {
    BreakSurfaceParticle particle;
    u8 unk_38[360];
} TrailParticleStorage;

typedef struct {
    u32 smoke;
    u32 cloud;
    u32 trail;
    u32 glare;
    u8 unk_10[240];
} ExplosionColorStorage;

typedef struct {
    s32 amount;
    u8 unk_04[492];
} PathFadeStorage;

typedef struct {
    f32 fade_in;
    f32 hold;
    f32 fade_out;
} ScreenFadeRates;

typedef struct {
    ScreenFadeRates rates;
    u8 unk_0C[244];
} ScreenFadeRateStorage;

typedef struct {
    ScreenFadeRates rates;
    u8 unk_0C[4];
} ScreenFadeRateSlot;

typedef struct {
    Vec3 guide;
    u8 unk_0C[548];
} GroundGuideStorage;

typedef struct {
    Vec4 constant;
    u8 unk_10[360];
} TieVectorStorage;

typedef struct {
    Vec3 up;
    u8 unk_0C[148];
} CameraUpStorage;

typedef struct {
    u32 words[4];
    u8 unk_10[376];
} SpriteConstantStorage;

typedef struct {
    s32 keys[203];
    u8 unk_32C[876];
} PaletteKeyStorage;

typedef struct {
    f32 xmin;
    f32 ymin;
    f32 xmax;
    f32 ymax;
} MarkerBounds;

typedef struct {
    MarkerBounds bounds;
    u8 unk_10[408];
} MarkerBoundsStorage;

typedef struct {
    f32 limit;
    f32 period;
    u32 odd_color;
    u32 even_color;
} CountdownBand;

typedef struct {
    CountdownBand bands[3];
    u8 unk_30[128];
} CountdownBandStorage;

typedef struct {
    s32 ids[13];
    u8 unk_34[156];
} ItemRowStorage;

typedef struct {
    u32 slots[10];
    u8 unk_28[264];
} PauseSlotStorage;

typedef struct {
    s32 label;
    u32 required;
    s32 help;
    s32 item;
} MenuUnlockRow;

typedef struct {
    MenuUnlockRow entries[14];
    u8 unk_E0[136];
} MenuUnlockStorage;

typedef struct {
    s32 unk_00;
    u32 price;
    s32 unk_08;
    u8 ownership_index;
    u8 unk_0D[3];
} ShopPageRow;

typedef struct {
    ShopPageRow entries[7];
    u8 unk_70[136];
} ShopPageStorage;

typedef struct {
    s32 names[3];
    u8 unk_0C[140];
} ModNameStorage;

typedef struct {
    s16 components[8];
    u8 unk_10[144];
} SelectionRectStorage;

typedef struct {
    Vec3 axis;
    u8 unk_0C[1572];
} ParticleAxisStorage;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    void *callbacks[3];
    u32 unk_14[3];
    void *callback_20;
    u32 unk_24;
} LinkedObjectDescriptor;

typedef struct {
    s32 next[3];
    u8 unk_0C[12];
} TriangleEdgeStorage;

typedef struct {
    Vec4 axis;
    u8 unk_10[144];
} PoseAxisStorage;

typedef struct {
    s32 kind;
    f32 damage;
    s32 element;
    s32 hit_class;
} AttackDamageRow;

typedef struct {
    u8 pad_00[1];
    ResourceNames resources;
} ResourceNamesAfter1;

typedef struct {
    u8 pad_00[2];
    ResourceNames resources;
} ResourceNamesAfter2;

typedef struct {
    u8 pad_00[3];
    ResourceNames resources;
} ResourceNamesAfter3;

typedef struct {
    u8 pad_00[4];
    ResourceNames resources;
} ResourceNamesAfter4;

typedef struct {
    u8 pad_00[5];
    ResourceNames resources;
} ResourceNamesAfter5;

typedef struct {
    u8 pad_00[6];
    ResourceNames resources;
} ResourceNamesAfter6;

typedef struct {
    u8 pad_00[7];
    ResourceNames resources;
} ResourceNamesAfter7;

typedef struct {
    u8 pad_00[12];
    ResourceNames resources;
} ResourceNamesAfter12;

typedef struct {
    u8 pad_00[15];
    ResourceNames resources;
} ResourceNamesAfter15;

typedef struct {
    u8 pad_00[2];
    ResourceNames resources;
    u8 unk_7A[16];
} ResourceNamesExtra;

typedef struct {
    Vec4 rows[38];
    u8 unk_260[16];
} ProjectileDamageData;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 drag;
    f32 turn_min;
    f32 turn_max;
    u32 color;
    ResourceNames resources;
} AnchorBurstData;

typedef struct {
    u32 keys[3];
    u8 unk_0C[124];
} SoundKeyTriple;

typedef struct {
    MotionSpring turn;
    f32 speed;
    ResourceNames resources;
} WaypointData;

typedef struct {
    MotionSpring spring;
    u8 unk_0C[156];
} MoveSpeedData;

typedef struct {
    u32 unk_00;
    void *method;
} TypeMethodSlot;

typedef struct {
    void *sites[11];
    u8 unk_2C[8];
} ExceptionTable11;

typedef struct {
    void *sites[20];
    u8 unk_50[8];
} ExceptionTable20;

typedef struct {
    u32 count;
    s32 first;
    char **names;
} VoiceSetRow;

typedef struct {
    Matrix transform;
    ResourceNames resources;
} RecordMatrixWithResources;

typedef struct {
    f32 value;
    ResourceNames resources;
} TorsoDrawWithResources;

typedef struct {
    s32 defaults[4];
    ResourceNames resources;
} ParticleDefaultWithResources;

typedef struct {
    AttackDamageRow entries[259];
    ResourceNames resources;
} AttackDamageWithResources;

typedef struct {
    f32 limits[8];
    ResourceNames resources;
} LimitsWithResources;

typedef struct {
    WeaponSample sample;
    u8 unk_0C[4];
} ActorSampleSlot;
