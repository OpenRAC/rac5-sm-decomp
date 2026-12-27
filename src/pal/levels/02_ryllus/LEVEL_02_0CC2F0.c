/* RAC5 role
 * Symbol: func_0CC2F0
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_0AD2C8 and func_0AD268 test whether the data around
 *   D_002CB230 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_00215AD8 and D_00215ADC times the zoom
 *   D_00215B38 while func_02ABB8(4) mirrors it. func_0CBDA0 draws markers and
 *   func_0CC1E0 draws one at a position derived from D_00215B48 and
 *   D_00215B4C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CD050
 */

/* LEVEL_02.REL:0x0CD050 */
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
extern Game *D_00208C2C;
extern Panel D_00342EF0;
extern int D_00215AD8;
extern int D_00215ADC;
extern float D_00215B38;
extern float D_00215B48;
extern float D_00215B4C;
extern Chunk D_002CB230[];

extern void func_0B2DC0(short x, short y, short right, short bottom, unsigned int color);
extern int func_0B4F68(unsigned int index, int enable);
extern void func_0B53B8(int id, unsigned int color, float time);
extern int func_0B5018(unsigned int id, Rect *out, float time);
extern void func_0AF5B0(unsigned int color);
extern long func_0AD2C8(void);
extern long func_0AD268(void);
extern int func_1382F8(int map, int kind);
extern void func_0AF5C0(int shadow);
extern int func_0AEF90(Rect *rect);
extern void func_0B10A0(short x, short y, int text);
extern void func_0B17B0(short x, short y, int text);
extern void func_0B01D0(short x, short y, int text);
extern void func_0B0468(short x, short y, int text, float sx, float sy);
extern int func_138860(int id);
extern void func_0AFA10(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_02ABB8(unsigned int bit);
extern void func_0B39D0(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0CBDA0(void);
extern void func_0AE5B0(float px, float py, float *ox, float *oy);
extern void func_0CBA30(short *px, short *py, float x, float y);
extern void func_0CC1E0(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_0AF9B8(void);
extern void func_0B5D10(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_002CB230[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_0B2DC0(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_0B5D10(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0CC2F0(void)
{
    Rect rect;

    func_0B2DC0(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_0B4F68(0x54C, 0);
    func_0B4F68(0x54D, 0);
    func_0B53B8(0x37, 0xFFFFFFFF, 0.0f);
    func_0B5018(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_0AF5B0(0xFFFFFFFF);
    func_0B5018(0x20B, &rect, 0.0f);
    if (func_0AD2C8()) {
        int name = func_1382F8(D_00208C2C->map, 0);

        if (name != 0) {
            func_0AF5C0(0);
            func_0B10A0(func_0AEF90(&rect), rect.bottom, name);
            func_0AF5C0(1);
        } else {
            func_0B10A0(func_0AEF90(&rect), rect.bottom, func_138860(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_0AD2C8()) {
            if (func_0AD268()) {
                Panel *panel = &D_00342EF0;
                void *list;

                func_0AFA10(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_02ABB8(4)) {
                    func_0B39D0(GetChunk(6)->texture, (float)panel->center_x - (float)D_00215AD8 * D_00215B38,
                                (float)panel->center_y + (float)D_00215ADC * D_00215B38, D_00215B38 * 512.0f, D_00215B38 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_0B39D0(GetChunk(6)->texture, (float)panel->center_x + (float)D_00215AD8 * D_00215B38,
                                (float)panel->center_y + (float)D_00215ADC * D_00215B38, D_00215B38 * 512.0f, D_00215B38 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0CBDA0();
                func_0AE5B0(D_00215B48, D_00215B4C, &fx, &fy);
                func_0CBA30(&px, &py, fx, fy);
                func_0CC1E0(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_0AF9B8();
            }
        } else {
            func_0B10A0(0xF0, 0x88, func_138860(0x1732));
        }
    }
    func_0B5018(0x20C, &rect, 0.0f);
    func_0B17B0(rect.right, rect.bottom, func_138860(0x15EE));
    func_0B5018(0x20D, &rect, 0.0f);
    func_0B01D0(rect.left, rect.bottom, func_138860(0x1681));
    func_0B4F68(0x54C, 1);
    func_0B4F68(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_0B5018(0x208, &rect, 0.0f);
    func_0B0468(rect.left, rect.bottom, func_138860(0x15EB), 0.9f, 0.9f);
    func_0B5018(0x209, &rect, 0.0f);
    func_0B0468(rect.left, rect.bottom, func_138860(0x15EA), 0.9f, 0.9f);
}
