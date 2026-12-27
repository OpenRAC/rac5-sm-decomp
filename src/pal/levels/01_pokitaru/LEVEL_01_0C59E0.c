/* RAC5 role
 * Symbol: func_0C59E0
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_0A69B8 and func_0A6958 test whether the data around
 *   D_002B3D30 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_00200B18 and D_00200B1C times the zoom
 *   D_00200B78 while func_02A3F0(4) mirrors it. func_0C5490 draws markers and
 *   func_0C58D0 draws one at a position derived from D_00200B88 and
 *   D_00200B8C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C6740
 */

/* LEVEL_01.REL:0x0C6740 */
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
extern Game *D_001F3FAC;
extern Panel D_0032B9F0;
extern int D_00200B18;
extern int D_00200B1C;
extern float D_00200B78;
extern float D_00200B88;
extern float D_00200B8C;
extern Chunk D_002B3D30[];

extern void func_0AC4B0(short x, short y, short right, short bottom, unsigned int color);
extern int func_0AE658(unsigned int index, int enable);
extern void func_0AEAA8(int id, unsigned int color, float time);
extern int func_0AE708(unsigned int id, Rect *out, float time);
extern void func_0A8CA0(unsigned int color);
extern long func_0A69B8(void);
extern long func_0A6958(void);
extern int func_131F48(int map, int kind);
extern void func_0A8CB0(int shadow);
extern int func_0A8680(Rect *rect);
extern void func_0AA790(short x, short y, int text);
extern void func_0AAEA0(short x, short y, int text);
extern void func_0A98C0(short x, short y, int text);
extern void func_0A9B58(short x, short y, int text, float sx, float sy);
extern int func_1324B0(int id);
extern void func_0A9100(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_02A3F0(unsigned int bit);
extern void func_0AD0C0(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0C5490(void);
extern void func_0A7CA0(float px, float py, float *ox, float *oy);
extern void func_0C5120(short *px, short *py, float x, float y);
extern void func_0C58D0(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_0A90A8(void);
extern void func_0AF400(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_002B3D30[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_0AC4B0(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_0AF400(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0C59E0(void)
{
    Rect rect;

    func_0AC4B0(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_0AE658(0x54C, 0);
    func_0AE658(0x54D, 0);
    func_0AEAA8(0x37, 0xFFFFFFFF, 0.0f);
    func_0AE708(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_0A8CA0(0xFFFFFFFF);
    func_0AE708(0x20B, &rect, 0.0f);
    if (func_0A69B8()) {
        int name = func_131F48(D_001F3FAC->map, 0);

        if (name != 0) {
            func_0A8CB0(0);
            func_0AA790(func_0A8680(&rect), rect.bottom, name);
            func_0A8CB0(1);
        } else {
            func_0AA790(func_0A8680(&rect), rect.bottom, func_1324B0(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_0A69B8()) {
            if (func_0A6958()) {
                Panel *panel = &D_0032B9F0;
                void *list;

                func_0A9100(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_02A3F0(4)) {
                    func_0AD0C0(GetChunk(6)->texture, (float)panel->center_x - (float)D_00200B18 * D_00200B78,
                                (float)panel->center_y + (float)D_00200B1C * D_00200B78, D_00200B78 * 512.0f, D_00200B78 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_0AD0C0(GetChunk(6)->texture, (float)panel->center_x + (float)D_00200B18 * D_00200B78,
                                (float)panel->center_y + (float)D_00200B1C * D_00200B78, D_00200B78 * 512.0f, D_00200B78 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0C5490();
                func_0A7CA0(D_00200B88, D_00200B8C, &fx, &fy);
                func_0C5120(&px, &py, fx, fy);
                func_0C58D0(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_0A90A8();
            }
        } else {
            func_0AA790(0xF0, 0x88, func_1324B0(0x1732));
        }
    }
    func_0AE708(0x20C, &rect, 0.0f);
    func_0AAEA0(rect.right, rect.bottom, func_1324B0(0x15EE));
    func_0AE708(0x20D, &rect, 0.0f);
    func_0A98C0(rect.left, rect.bottom, func_1324B0(0x1681));
    func_0AE658(0x54C, 1);
    func_0AE658(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_0AE708(0x208, &rect, 0.0f);
    func_0A9B58(rect.left, rect.bottom, func_1324B0(0x15EB), 0.9f, 0.9f);
    func_0AE708(0x209, &rect, 0.0f);
    func_0A9B58(rect.left, rect.bottom, func_1324B0(0x15EA), 0.9f, 0.9f);
}
