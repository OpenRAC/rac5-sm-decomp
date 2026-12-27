/* RAC5 role
 * Symbol: func_0A6028
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_087280 and func_087220 test whether the data around
 *   D_001CBD70 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_00155798 and D_0015579C times the zoom
 *   D_001557F8 while func_023BC8(4) mirrors it. func_0A5AD8 draws markers and
 *   func_0A5F18 draws one at a position derived from D_00155808 and
 *   D_0015580C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A6CD8, LEVEL_21.REL + 0x0A6CD8
 */

/* LEVEL_15.REL:0x0A6CD8 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    unsigned short left;
    unsigned short pad_02;
    unsigned short top;
    unsigned short pad_06;
    unsigned short right;
    unsigned short pad_0A;
    unsigned short bottom;
    unsigned short pad_0E;
    int center_x;
    int center_y;
} Panel;

typedef struct {
    char pad_00[0x1C6C];
    int map;
} Game;

typedef struct {
    char pad_00[0x1800];
    void *texture;
    char pad_1804[0x10000 - 0x1804];
} Chunk;

typedef struct {
    char pad_00[0x54];
    void *list;
} DisplayState;

extern DisplayState db_dlist;
extern Game *D_00148C2C;
extern Panel D_00243230;
extern int D_00155798;
extern int D_0015579C;
extern float D_001557F8;
extern float D_00155808;
extern float D_0015580C;
extern Chunk D_001CBD70[];

extern void func_08CD78(short x, short y, short right, short bottom, unsigned int color);
extern int func_08EF20(unsigned int index, int enable);
extern void func_08F370(int id, unsigned int color, float time);
extern int func_08EFD0(unsigned int id, Rect *out, float time);
extern void func_089568(unsigned int color);
extern long func_087280(void);
extern long func_087220(void);
extern int func_0F0E10(int map, int kind);
extern void func_089578(int shadow);
extern int func_088F48(Rect *rect);
extern void func_08B058(short x, short y, int text);
extern void func_08B768(short x, short y, int text);
extern void func_08A188(short x, short y, int text);
extern void func_08A420(short x, short y, int text, float sx, float sy);
extern int func_0F1378(int id);
extern void func_0899C8(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_023BC8(unsigned int bit);
extern void func_08D988(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0A5AD8(void);
extern void func_088568(float px, float py, float *ox, float *oy);
extern void func_0A5768(short *px, short *py, float x, float y);
extern void func_0A5F18(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_089970(void);
extern void func_08FCC8(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_001CBD70[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_08CD78(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_08FCC8(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0A6028(void)
{
    Rect rect;

    func_08CD78(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_08EF20(0x54C, 0);
    func_08EF20(0x54D, 0);
    func_08F370(0x37, 0xFFFFFFFF, 0.0f);
    func_08EFD0(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x20B, &rect, 0.0f);
    if (func_087280()) {
        int name = func_0F0E10(D_00148C2C->map, 0);

        if (name != 0) {
            func_089578(0);
            func_08B058(func_088F48(&rect), rect.bottom, name);
            func_089578(1);
        } else {
            func_08B058(func_088F48(&rect), rect.bottom, func_0F1378(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_087280()) {
            if (func_087220()) {
                Panel *panel = &D_00243230;
                void *list;

                func_0899C8(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_023BC8(4)) {
                    func_08D988(GetChunk(6)->texture, (float)panel->center_x - (float)D_00155798 * D_001557F8,
                                (float)panel->center_y + (float)D_0015579C * D_001557F8, D_001557F8 * 512.0f, D_001557F8 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_08D988(GetChunk(6)->texture, (float)panel->center_x + (float)D_00155798 * D_001557F8,
                                (float)panel->center_y + (float)D_0015579C * D_001557F8, D_001557F8 * 512.0f, D_001557F8 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0A5AD8();
                func_088568(D_00155808, D_0015580C, &fx, &fy);
                func_0A5768(&px, &py, fx, fy);
                func_0A5F18(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_089970();
            }
        } else {
            func_08B058(0xF0, 0x88, func_0F1378(0x1732));
        }
    }
    func_08EFD0(0x20C, &rect, 0.0f);
    func_08B768(rect.right, rect.bottom, func_0F1378(0x15EE));
    func_08EFD0(0x20D, &rect, 0.0f);
    func_08A188(rect.left, rect.bottom, func_0F1378(0x1681));
    func_08EF20(0x54C, 1);
    func_08EF20(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_08EFD0(0x208, &rect, 0.0f);
    func_08A420(rect.left, rect.bottom, func_0F1378(0x15EB), 0.9f, 0.9f);
    func_08EFD0(0x209, &rect, 0.0f);
    func_08A420(rect.left, rect.bottom, func_0F1378(0x15EA), 0.9f, 0.9f);
}
