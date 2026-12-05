typedef struct Settings {
    char pad_00[8];
    unsigned int flags;
    char pad_0C[0x18];
    int index;
    float f_28;
    float f_2C;
    float f_30;
    float f_34;
    int w_38;
    char pad_3C[8];
    int w_44;
} Settings;

extern int MENU_PAGE;
extern Settings *CONTROL_OPTIONS;
typedef struct { char reserved[0x50]; int row6; } MenuFlags;
extern MenuFlags *MENU_FLAGS;
extern char MENU_ROWS[];
extern int PRESET_TEXT[];
extern int PAGE_TEXT[];
extern int ACTIVE_PAGE_TEXT;

extern int SET_MENU_ROW(void *obj, int row, int a, int id, int b);
extern int SET_ROW_STATE(void *obj, int row, int a, int b);
