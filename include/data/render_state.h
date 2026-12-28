/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    f32 u;
    f32 v;
} TextureCoordinates;

typedef struct {
    s32 index;
    u32 value;
} PaletteLayer;

typedef struct {
    f32 limit;
    u8 unk_04[12];
} ShrubRange;

typedef struct {
    Vec4 color;
    u8 unk_10[4];
} LightColorBlock;

typedef struct {
    f32 weight;
    u8 unk_04[12];
} ShadowBlend;

typedef struct {
    f32 elapsed;
    u8 unk_04[16];
} BlurClock;

typedef struct {
    u32 mode[4];
    u8 unk_10[4];
} QuadModePacket;

typedef struct {
    void *views[3];
} MapViewRow;

typedef struct {
    s32 key;
    PaletteLayer layers[4];
} PaletteRow;

typedef struct {
    Vec4 *points;
    s32 length;
    u8 *segments;
    u32 frames;
    u32 limit;
    u32 first;
    u32 fade;
    s32 linger_min;
    s32 linger_max;
} TrailFrames;

typedef struct {
    PaletteRow row;
    u8 unk_24[4];
} PaletteRowStorage;

typedef struct {
    s32 first_image;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
    u8 ready;
    u8 pad_25[3];
    f32 inverse_width;
    f32 inverse_depth;
    f32 width;
    f32 height;
} MapViewFields;

typedef struct {
    char *name;
    MapViewFields fields;
} MapViewEntry;
