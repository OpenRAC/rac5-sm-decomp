/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u8 side[2];
} MatchSkinVariants;

typedef struct {
    u32 mode[3][2];
} MatchLevelMasks;

typedef struct {
    void *sound;
} MatchSoundRef;

typedef struct {
    s32 *entry;
} MatchKillLookup;

typedef struct {
    char *position;
} MatchLogCursor;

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
    s32 id[4];
} MatchIconList;

typedef struct {
    void *entries;
    s32 count;
} MatchMenuCursor;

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
    char *text;
} MatchMessage;

typedef struct {
    void *object;
} MatchObjectRef;

typedef struct {
    f32 x;
    f32 y;
} MatchMarkerSize;

typedef struct {
    s32 side[2];
} MatchPanelPair;

typedef struct {
    u8 unk_00[36];
} MatchBlasterSettings;

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
} MatchSpring;

typedef struct {
    MatchSpring spring;
    u8 unk_0C[124];
} MatchSpringBlock;

typedef struct {
    MatchSpring spring;
    u8 unk_0C[140];
} MatchSpawnerBlock;

typedef struct {
    Vec3 offset[7];
    u8 unk_54[4];
} MatchFragmentOffsets;

typedef struct {
    u8 unk_00[24];
} MatchEffectEntry;

typedef struct {
    u8 unk_00[40];
} MatchBreakEffect;

typedef struct {
    f32 m[3][3];
} MatchCellMatrix;

typedef struct {
    f32 values[12];
} MatchTemplatePiece;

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
    Vec3 size;
    u8 unk_0C[4];
} MatchEffectSize;

typedef struct {
    s32 id[3];
    u8 unk_0C[4];
} MatchIdBlock;

typedef struct {
    u8 unk_00[28];
    u32 colour;
} MatchMenuState;

typedef struct {
    Vec3 offset[3][3];
    u8 unk_6C[4];
} MatchCellOffsets;

typedef struct {
    u8 unk_00[204];
    u8 enabled;
    u8 unk_CD[27];
} MatchMenuItem;
