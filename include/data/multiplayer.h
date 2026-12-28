/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    u32 mode[3][2];
} MatchLevelMasks;

typedef struct {
    u32 unk_00;
    s32 kind;
    s32 direction;
    s32 icon;
    s32 mode;
    f32 amount;
    f32 time;
    f32 period;
    s16 x;
    s16 y;
    u8 rising;
    u8 unk_25[3];
} MatchPanelSlot;

typedef struct {
    u32 label;
    u32 *values[2];
    u8 unk_0C[32];
} MatchStatRow;

typedef struct {
    s32 friendly_fire;
    s32 mode;
    s32 limit;
    u32 settings_mode;
    s32 unk_10;
    u32 time;
    u32 score;
    u32 options;
} MatchSettings;

typedef struct {
    u8 unk_00[48];
    void *item;
    u8 unk_34[180];
} MatchSetupLink;

typedef struct {
    s32 icon;
    s32 frame;
    s32 unk_08;
    s32 region;
} MatchUnlockSlot;

typedef struct {
    s32 frame;
    s32 marker;
    s32 unk_08;
    s32 label;
} MatchWeaponSlot;

typedef struct {
    Vec3 offset[7];
    u8 unk_54[4];
} MatchFragmentOffsets;

typedef struct {
    f32 m[3][3];
} MatchCellMatrix;

typedef struct {
    Vec3 target[2];
    u8 unk_18[8];
} MatchCameraTargets;

typedef struct {
    f32 translation_y;
    u8 unk_04[12];
} MatchTranslation;

typedef struct {
    u8 unk_00[8];
    f32 time;
    u8 unk_0C[20];
} MatchTimerBlock;

typedef struct {
    s32 id[3];
    u8 unk_0C[4];
} MatchIdBlock;

typedef struct {
    Vec3 offset[3][3];
    u8 unk_6C[4];
} MatchCellOffsets;

typedef struct {
    char text[20];
    s32 *table;
} MatchOptionLink;

typedef struct {
    MatchSettings settings;
    MatchOptionLink links[3];
    char text[4][10];
} MatchOptions;

typedef struct {
    s32 skins[2];
    f32 timers[2];
} MatchPlayers;

typedef struct {
    u32 unk_00[2];
    f32 unk_08;
    u32 unk_0C[13];
    u32 unk_40[4];
} MatchWeaponStats;

typedef struct {
    u8 unk_00[8];
    f32 speed_low;
    f32 speed_high;
    u8 unk_10[104];
    f32 height;
    u8 unk_7C[8];
    f32 scale;
    u8 unk_88[4];
    f32 duration;
    u8 unk_90[4];
    f32 strength;
    s32 effect;
    u8 unk_9C[4];
    ResourceNames resources;
} MatchSpawnEffect;

typedef struct {
    s32 count_low;
    s32 count_high;
    f32 angle_low;
    f32 angle_high;
    s32 unk_10;
    s32 unk_14;
    f32 x_low;
    f32 x_high;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 z_low;
    f32 z_high;
    f32 unk_34;
    u8 unk_38;
    u8 unk_39;
    u8 id;
    u8 unk_3B[5];
} MatchParticleRange;

typedef struct {
    f32 weight[16];
    ResourceNames resources;
} MatchCrateWeights;

typedef struct {
    PaletteLayer layers[4];
    GiantLinkInfo link;
    u8 unk_48[1080];
} MatchPaletteTail;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 shade_min;
    f32 shade_max;
    u8 unk_20[8];
    u32 colour;
    u8 unk_2C[4];
    ResourceNames resources;
} MatchConeSettings;

typedef struct {
    u32 key;
    void *handlers[4];
} MatchScreenHandlers;

typedef struct {
    f32 x0;
    f32 x1;
    s32 unk_08;
    s32 unk_0C;
    f32 y0;
    f32 y1;
    f32 width;
    s32 unk_1C;
    s32 unk_20;
    u8 unk_24[4];
} MatchPulseBox;

typedef struct {
    u32 unk_00;
    f32 unk_04;
    f32 spin;
    s32 unk_0C;
    u8 unk_10[136];
} MatchPulseParticleBlock;

typedef struct {
    u8 animations[4];
    u8 unk_04[132];
} MatchRobotAttackBlock;

typedef struct {
    Vec3 rows[3];
    u8 unk_24[124];
} MatchVectorTableBlock;

typedef struct {
    u8 unk_00[18];
    ResourceNames resources;
} MatchTextPoolBlock;

typedef struct {
    MatchScreenHandlers screens[14];
    u8 unk_118[8];
} MenuScreens;

typedef struct {
    MotionSpring spring;
    u8 unk_0C[140];
} SpawnerSpring;
