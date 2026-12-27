/* RAC5 role
 * Symbol: func_0C3F88
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_0A4F78 and func_0A4F18 test whether the data around
 *   D_0029FBF0 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_001EFE98 and D_001EFE9C times the zoom
 *   D_001EFEF8 while func_029068(4) mirrors it. func_0C3A38 draws markers and
 *   func_0C3E78 draws one at a position derived from D_001EFF08 and
 *   D_001EFF0C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C4CD8
 */

/* LEVEL_05.REL:0x0C4CD8 */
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
extern Game *D_001E332C;
extern Panel D_003178B0;
extern int D_001EFE98;
extern int D_001EFE9C;
extern float D_001EFEF8;
extern float D_001EFF08;
extern float D_001EFF0C;
extern Chunk D_0029FBF0[];

extern void func_0AAA70(short x, short y, short right, short bottom, unsigned int color);
extern int func_0ACC18(unsigned int index, int enable);
extern void func_0AD068(int id, unsigned int color, float time);
extern int func_0ACCC8(unsigned int id, Rect *out, float time);
extern void func_0A7260(unsigned int color);
extern long func_0A4F78(void);
extern long func_0A4F18(void);
extern int func_12D8C0(int map, int kind);
extern void func_0A7270(int shadow);
extern int func_0A6C40(Rect *rect);
extern void func_0A8D50(short x, short y, int text);
extern void func_0A9460(short x, short y, int text);
extern void func_0A7E80(short x, short y, int text);
extern void func_0A8118(short x, short y, int text, float sx, float sy);
extern int func_12DE28(int id);
extern void func_0A76C0(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_029068(unsigned int bit);
extern void func_0AB680(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0C3A38(void);
extern void func_0A6260(float px, float py, float *ox, float *oy);
extern void func_0C36C8(short *px, short *py, float x, float y);
extern void func_0C3E78(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_0A7668(void);
extern void func_0AD9C0(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_0029FBF0[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_0AAA70(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_0AD9C0(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0C3F88(void)
{
    Rect rect;

    func_0AAA70(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_0ACC18(0x54C, 0);
    func_0ACC18(0x54D, 0);
    func_0AD068(0x37, 0xFFFFFFFF, 0.0f);
    func_0ACCC8(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_0A7260(0xFFFFFFFF);
    func_0ACCC8(0x20B, &rect, 0.0f);
    if (func_0A4F78()) {
        int name = func_12D8C0(D_001E332C->map, 0);

        if (name != 0) {
            func_0A7270(0);
            func_0A8D50(func_0A6C40(&rect), rect.bottom, name);
            func_0A7270(1);
        } else {
            func_0A8D50(func_0A6C40(&rect), rect.bottom, func_12DE28(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_0A4F78()) {
            if (func_0A4F18()) {
                Panel *panel = &D_003178B0;
                void *list;

                func_0A76C0(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_029068(4)) {
                    func_0AB680(GetChunk(6)->texture, (float)panel->center_x - (float)D_001EFE98 * D_001EFEF8,
                                (float)panel->center_y + (float)D_001EFE9C * D_001EFEF8, D_001EFEF8 * 512.0f, D_001EFEF8 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_0AB680(GetChunk(6)->texture, (float)panel->center_x + (float)D_001EFE98 * D_001EFEF8,
                                (float)panel->center_y + (float)D_001EFE9C * D_001EFEF8, D_001EFEF8 * 512.0f, D_001EFEF8 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0C3A38();
                func_0A6260(D_001EFF08, D_001EFF0C, &fx, &fy);
                func_0C36C8(&px, &py, fx, fy);
                func_0C3E78(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_0A7668();
            }
        } else {
            func_0A8D50(0xF0, 0x88, func_12DE28(0x1732));
        }
    }
    func_0ACCC8(0x20C, &rect, 0.0f);
    func_0A9460(rect.right, rect.bottom, func_12DE28(0x15EE));
    func_0ACCC8(0x20D, &rect, 0.0f);
    func_0A7E80(rect.left, rect.bottom, func_12DE28(0x1681));
    func_0ACC18(0x54C, 1);
    func_0ACC18(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_0ACCC8(0x208, &rect, 0.0f);
    func_0A8118(rect.left, rect.bottom, func_12DE28(0x15EB), 0.9f, 0.9f);
    func_0ACCC8(0x209, &rect, 0.0f);
    func_0A8118(rect.left, rect.bottom, func_12DE28(0x15EA), 0.9f, 0.9f);
}
