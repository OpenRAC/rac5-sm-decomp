/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    u16 x;
    u16 y;
    u16 size;
    u16 picture;
} LevelSelectSlot;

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
    s32 unk_00;
    s32 type;
    u8 unk_08[8];
    void *entries[11];
    u32 level;
    u8 unk_40[24];
} GadgetRecord;

typedef struct {
    void **items;
    u32 count;
    s32 selection;
    f32 text_scale;
    f32 selected_text_scale;
    u32 flags;
    u32 widget_color;
    u32 cursor_color;
    u32 selected_color;
    u8 unk_24[36];
    s32 item_height;
    u8 unk_4C[4];
    s32 limit_top;
    s32 limit_bottom;
    s32 limit_left;
    s32 limit_right;
    u8 unk_60[20];
    u32 items_per_page;
    u32 separator_color;
    u32 selected_separator_color;
    u8 unk_80[8];
    s32 inner_top;
    s32 inner_bottom;
    u32 inner_left;
    s32 inner_right;
    s32 scroll_bar_mode;
    u8 scroll_bar_overlaps;
    u8 unk_9D[3];
    s32 scroll_bar_border;
    u8 hide_cursor;
    u8 unk_A5[3];
} PauseMenu;

typedef struct {
    KeyValuePair entries[15];
    u8 unk_78[8];
} LevelMenuList;

typedef struct {
    KeyValuePair entries[11];
    u8 unk_58[4];
} SelectionList;

typedef struct {
    s32 count;
    s32 segments;
    s32 stride;
    s32 unk_0C;
    s32 *items;
    s32 selected;
    u8 unk_18[16];
} QuickSelectPage;

typedef struct {
    u32 state;
    s32 previous;
    u32 request;
    s32 next;
    u32 unk_10;
    s32 selected;
    u8 open;
    u8 locked;
    u8 unk_1A[2];
    s32 mode;
    u32 color;
    u8 unk_24[8];
    s32 delay;
    s32 pressed;
    s32 released;
    u8 unk_38[4];
    u8 unk_3C;
    u8 unk_3D[3];
    s32 colors[5];
    s32 unk_54;
    s32 page;
    u8 entry_active;
    u8 unk_5D[11];
    QuickSelectPage *data;
} QuickSelectSlot;

typedef struct {
    s32 id;
    s32 text;
    u8 kind;
    u8 unk_09[3];
    s32 unk_0C;
} CollectionMovie;

typedef struct {
    CollectionMovie entries[38];
    u8 unk_260[8];
} CollectionMovieList;

typedef struct {
    PauseMenu menu;
    u8 unk_A8[8];
} SelectionMenuStorage;

typedef struct {
    u8 unk_00[48];
    void *item;
    u8 unk_34[152];
    u8 enabled;
    u8 unk_CD[27];
} LinkedMenuItem;

typedef struct {
    PauseMenu menu;
    u8 unk_A8[4];
} PauseMenuStorage;

typedef struct {
    u32 unk_00[2];
    f32 unk_08;
    u32 unk_0C;
    s32 name;
    s32 description;
    s32 icon;
    u32 price;
    u32 experience_needed;
    u32 unk_24[4];
    u32 ammo_price;
    u32 ammo_max;
    s32 ammo_pack;
    u32 unk_40[2];
} GadgetLevelStats;

typedef struct {
    GadgetLevelStats stats;
    u32 unk_48[2];
} GadgetLevelEntry;

typedef struct {
    GadgetLevelStats stats;
    u32 unk_48[6];
} GadgetLevelStorage;

typedef struct {
    u32 unk_00[5];
    s32 name;
    s32 price;
    u32 unk_1C;
} GadgetModEntry;

typedef struct {
    u32 selected_color;
    u8 unk_04[36];
    s32 item_height;
    u8 unk_2C[4];
    s32 limit_top;
    s32 limit_bottom;
    s32 limit_left;
    s32 limit_right;
    u8 unk_40[20];
    u32 items_per_page;
    u8 unk_58[120];
} InputPageStorage;

typedef struct {
    char *text;
    u8 unk_04[20];
} MessageTextStorage;

typedef struct {
    s32 text;
    u32 widget;
    u32 box_widget;
    u8 is_string;
    u8 pad_0D[3];
    u32 icon;
    u32 icon_box;
    u32 color;
    u32 selected_color;
    u32 inactive_color;
    u8 use_node_color;
    u8 pad_25[3];
    s32 justify;
    u32 icon_color;
} MenuNode;

typedef struct {
    MenuNode nodes[4];
    f32 scale_x;
    f32 scale_y;
    u32 widget;
    u8 enabled;
    u8 visible;
    u8 unk_CE[2];
    s32 action;
    u8 unk_D4[12];
    u8 use_hack_color;
    u8 unk_E1[7];
} MenuItem;
