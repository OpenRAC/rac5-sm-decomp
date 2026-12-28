/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u16 x;
    u16 y;
    u16 size;
    u16 picture;
} LevelSelectSlot;

typedef struct {
    s32 next[4];
} QuickSelectNeighbors;

typedef struct {
    s32 gadget[6];
} GadgetGridRow;

typedef struct {
    s32 unlock_bit;
    u16 text_id;
    u16 unk_06;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
} CollectionListItem;

typedef struct {
    s32 key;
    u8 unk_04[20];
} VendorLookupEntry;

typedef struct {
    f32 x;
    f32 y;
    f32 size;
    f32 height;
    u8 upright;
    u8 unk_11[3];
} PartPreviewPlacement;

typedef struct {
    PartPreviewPlacement column[5][2];
} PartPreviewRow;

typedef struct {
    s32 gadget[5];
} WeaponGridRow;

typedef struct {
    s32 icon;
    u8 unk_04[200];
    u8 marked;
    u8 unk_CD[27];
} SlotMenuItem;

typedef struct {
    f32 pan_scale;
    u8 unk_04[4];
} MapPanSettings;

typedef struct {
    f32 z;
    u8 unk_04[8];
} PreviewDepthSettings;
