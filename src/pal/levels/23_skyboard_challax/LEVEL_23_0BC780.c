/* RAC5 role
 * Symbol: func_0BC780
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_09D728 and func_09D6C8 test whether the data around
 *   D_00285170 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_001D3F18 and D_001D3F1C times the zoom
 *   D_001D3F78 while func_027F60(4) mirrors it. func_0BC230 draws markers and
 *   func_0BC670 draws one at a position derived from D_001D3F88 and
 *   D_001D3F8C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BD470
 */

/* LEVEL_23.REL:0x0BD470 */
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
extern Game *D_001C73AC;
extern Panel D_002FCE30;
extern int D_001D3F18;
extern int D_001D3F1C;
extern float D_001D3F78;
extern float D_001D3F88;
extern float D_001D3F8C;
extern Chunk D_00285170[];

extern void func_0A3220(short x, short y, short right, short bottom, unsigned int color);
extern int func_0A53C8(unsigned int index, int enable);
extern void func_0A5818(int id, unsigned int color, float time);
extern int func_0A5478(unsigned int id, Rect *out, float time);
extern void func_09FA10(unsigned int color);
extern long func_09D728(void);
extern long func_09D6C8(void);
extern int func_1236C0(int map, int kind);
extern void func_09FA20(int shadow);
extern int func_09F3F0(Rect *rect);
extern void func_0A1500(short x, short y, int text);
extern void func_0A1C10(short x, short y, int text);
extern void func_0A0630(short x, short y, int text);
extern void func_0A08C8(short x, short y, int text, float sx, float sy);
extern int func_123C28(int id);
extern void func_09FE70(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_027F60(unsigned int bit);
extern void func_0A3E30(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0BC230(void);
extern void func_09EA10(float px, float py, float *ox, float *oy);
extern void func_0BBEC0(short *px, short *py, float x, float y);
extern void func_0BC670(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_09FE18(void);
extern void func_0A6170(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_00285170[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_0A3220(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_0A6170(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0BC780(void)
{
    Rect rect;

    func_0A3220(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_0A53C8(0x54C, 0);
    func_0A53C8(0x54D, 0);
    func_0A5818(0x37, 0xFFFFFFFF, 0.0f);
    func_0A5478(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_09FA10(0xFFFFFFFF);
    func_0A5478(0x20B, &rect, 0.0f);
    if (func_09D728()) {
        int name = func_1236C0(D_001C73AC->map, 0);

        if (name != 0) {
            func_09FA20(0);
            func_0A1500(func_09F3F0(&rect), rect.bottom, name);
            func_09FA20(1);
        } else {
            func_0A1500(func_09F3F0(&rect), rect.bottom, func_123C28(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_09D728()) {
            if (func_09D6C8()) {
                Panel *panel = &D_002FCE30;
                void *list;

                func_09FE70(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_027F60(4)) {
                    func_0A3E30(GetChunk(6)->texture, (float)panel->center_x - (float)D_001D3F18 * D_001D3F78,
                                (float)panel->center_y + (float)D_001D3F1C * D_001D3F78, D_001D3F78 * 512.0f, D_001D3F78 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_0A3E30(GetChunk(6)->texture, (float)panel->center_x + (float)D_001D3F18 * D_001D3F78,
                                (float)panel->center_y + (float)D_001D3F1C * D_001D3F78, D_001D3F78 * 512.0f, D_001D3F78 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0BC230();
                func_09EA10(D_001D3F88, D_001D3F8C, &fx, &fy);
                func_0BBEC0(&px, &py, fx, fy);
                func_0BC670(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_09FE18();
            }
        } else {
            func_0A1500(0xF0, 0x88, func_123C28(0x1732));
        }
    }
    func_0A5478(0x20C, &rect, 0.0f);
    func_0A1C10(rect.right, rect.bottom, func_123C28(0x15EE));
    func_0A5478(0x20D, &rect, 0.0f);
    func_0A0630(rect.left, rect.bottom, func_123C28(0x1681));
    func_0A53C8(0x54C, 1);
    func_0A53C8(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_0A5478(0x208, &rect, 0.0f);
    func_0A08C8(rect.left, rect.bottom, func_123C28(0x15EB), 0.9f, 0.9f);
    func_0A5478(0x209, &rect, 0.0f);
    func_0A08C8(rect.left, rect.bottom, func_123C28(0x15EA), 0.9f, 0.9f);
}
