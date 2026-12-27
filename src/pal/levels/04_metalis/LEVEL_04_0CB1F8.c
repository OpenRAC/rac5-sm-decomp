/* RAC5 role
 * Symbol: func_0CB1F8
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_0ABBC8 and func_0ABB68 test whether the data around
 *   D_002CE530 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_00219FD8 and D_00219FDC times the zoom
 *   D_0021A038 while func_029E98(4) mirrors it. func_0CACA8 draws markers and
 *   func_0CB0E8 draws one at a position derived from D_0021A048 and
 *   D_0021A04C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CBF58
 */

/* LEVEL_04.REL:0x0CBF58 */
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
extern Game *D_0020D12C;
extern Panel D_003461F0;
extern int D_00219FD8;
extern int D_00219FDC;
extern float D_0021A038;
extern float D_0021A048;
extern float D_0021A04C;
extern Chunk D_002CE530[];

extern void func_0B1700(short x, short y, short right, short bottom, unsigned int color);
extern int func_0B38A8(unsigned int index, int enable);
extern void func_0B3CF8(int id, unsigned int color, float time);
extern int func_0B3958(unsigned int id, Rect *out, float time);
extern void func_0ADEF0(unsigned int color);
extern long func_0ABBC8(void);
extern long func_0ABB68(void);
extern int func_13E3C8(int map, int kind);
extern void func_0ADF00(int shadow);
extern int func_0AD890(Rect *rect);
extern void func_0AF9E0(short x, short y, int text);
extern void func_0B00F0(short x, short y, int text);
extern void func_0AEB10(short x, short y, int text);
extern void func_0AEDA8(short x, short y, int text, float sx, float sy);
extern int func_13E930(int id);
extern void func_0AE350(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_029E98(unsigned int bit);
extern void func_0B2310(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0CACA8(void);
extern void func_0ACEB0(float px, float py, float *ox, float *oy);
extern void func_0CA938(short *px, short *py, float x, float y);
extern void func_0CB0E8(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_0AE2F8(void);
extern void func_0B4650(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_002CE530[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_0B1700(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_0B4650(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0CB1F8(void)
{
    Rect rect;

    func_0B1700(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_0B38A8(0x54C, 0);
    func_0B38A8(0x54D, 0);
    func_0B3CF8(0x37, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_0ADEF0(0xFFFFFFFF);
    func_0B3958(0x20B, &rect, 0.0f);
    if (func_0ABBC8()) {
        int name = func_13E3C8(D_0020D12C->map, 0);

        if (name != 0) {
            func_0ADF00(0);
            func_0AF9E0(func_0AD890(&rect), rect.bottom, name);
            func_0ADF00(1);
        } else {
            func_0AF9E0(func_0AD890(&rect), rect.bottom, func_13E930(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_0ABBC8()) {
            if (func_0ABB68()) {
                Panel *panel = &D_003461F0;
                void *list;

                func_0AE350(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_029E98(4)) {
                    func_0B2310(GetChunk(6)->texture, (float)panel->center_x - (float)D_00219FD8 * D_0021A038,
                                (float)panel->center_y + (float)D_00219FDC * D_0021A038, D_0021A038 * 512.0f, D_0021A038 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_0B2310(GetChunk(6)->texture, (float)panel->center_x + (float)D_00219FD8 * D_0021A038,
                                (float)panel->center_y + (float)D_00219FDC * D_0021A038, D_0021A038 * 512.0f, D_0021A038 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0CACA8();
                func_0ACEB0(D_0021A048, D_0021A04C, &fx, &fy);
                func_0CA938(&px, &py, fx, fy);
                func_0CB0E8(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_0AE2F8();
            }
        } else {
            func_0AF9E0(0xF0, 0x88, func_13E930(0x1732));
        }
    }
    func_0B3958(0x20C, &rect, 0.0f);
    func_0B00F0(rect.right, rect.bottom, func_13E930(0x15EE));
    func_0B3958(0x20D, &rect, 0.0f);
    func_0AEB10(rect.left, rect.bottom, func_13E930(0x1681));
    func_0B38A8(0x54C, 1);
    func_0B38A8(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_0B3958(0x208, &rect, 0.0f);
    func_0AEDA8(rect.left, rect.bottom, func_13E930(0x15EB), 0.9f, 0.9f);
    func_0B3958(0x209, &rect, 0.0f);
    func_0AEDA8(rect.left, rect.bottom, func_13E930(0x15EA), 0.9f, 0.9f);
}
