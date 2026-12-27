/* RAC5 role
 * Symbol: func_0B3E90
 * Name: DrawMapScreen
 * Kind: inferred
 * Subsystem: Interface / Map screen
 * Confidence: medium
 * Behavior: Draws one full-screen page: a dark background, a framed area,
 *   the name of the current level, a zoomed and scrolled picture with a marker
 *   on it, and four captions with two icons. When the picture data is not
 *   loaded a message text is drawn instead, and when the level has no name a
 *   fallback text is used.
 * Evidence: func_094FC8 and func_094F68 test whether the data around
 *   D_002098F0 is present, and the texture of its seventh chunk is drawn at
 *   the panel center moved by D_0015FE98 and D_0015FE9C times the zoom
 *   D_0015FEF8 while func_024988(4) mirrors it. func_0B3940 draws markers and
 *   func_0B3D80 draws one at a position derived from D_0015FF08 and
 *   D_0015FF0C. The page name is inferred from these uses; the texts behind
 *   the ids are not decoded.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B4B80
 */

/* LEVEL_22.REL:0x0B4B80 */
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
extern Game *D_0015332C;
extern Panel D_002815B0;
extern int D_0015FE98;
extern int D_0015FE9C;
extern float D_0015FEF8;
extern float D_0015FF08;
extern float D_0015FF0C;
extern Chunk D_002098F0[];

extern void func_09AAC0(short x, short y, short right, short bottom, unsigned int color);
extern int func_09CC68(unsigned int index, int enable);
extern void func_09D0B8(int id, unsigned int color, float time);
extern int func_09CD18(unsigned int id, Rect *out, float time);
extern void func_0972B0(unsigned int color);
extern long func_094FC8(void);
extern long func_094F68(void);
extern int func_109418(int map, int kind);
extern void func_0972C0(int shadow);
extern int func_096C90(Rect *rect);
extern void func_098DA0(short x, short y, int text);
extern void func_0994B0(short x, short y, int text);
extern void func_097ED0(short x, short y, int text);
extern void func_098168(short x, short y, int text, float sx, float sy);
extern int func_109980(int id);
extern void func_097710(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, int on);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern int func_024988(unsigned int bit);
extern void func_09B6D0(void *texture, short x, short y, unsigned short width, unsigned short height, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0B3940(void);
extern void func_0962B0(float px, float py, float *ox, float *oy);
extern void func_0B35D0(short *px, short *py, float x, float y);
extern void func_0B3D80(short x, short y, int size, unsigned int back, unsigned int front);
extern void func_0976B8(void);
extern void func_09DA10(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float time);

static __inline__ Chunk *GetChunk(int index)
{
    return &D_002098F0[index];
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_09AAC0(rect->left, rect->top, rect->right, rect->bottom, color);
}

static __inline__ void DrawIcon(int id, float scale, float time)
{
    func_09DA10(id, 0, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, time);
}

void func_0B3E90(void)
{
    Rect rect;

    func_09AAC0(0, 0, 0x1E0, 0x110, 0xFF100000);
    func_09CC68(0x54C, 0);
    func_09CC68(0x54D, 0);
    func_09D0B8(0x37, 0xFFFFFFFF, 0.0f);
    func_09CD18(0x20A, &rect, 0.0f);
    FillRect(&rect, 0xFF8C6F48);
    func_0972B0(0xFFFFFFFF);
    func_09CD18(0x20B, &rect, 0.0f);
    if (func_094FC8()) {
        int name = func_109418(D_0015332C->map, 0);

        if (name != 0) {
            func_0972C0(0);
            func_098DA0(func_096C90(&rect), rect.bottom, name);
            func_0972C0(1);
        } else {
            func_098DA0(func_096C90(&rect), rect.bottom, func_109980(0x15ED));
        }
    }
    {
        float fx = 0.0f;
        float fy = 0.0f;
        short px = 0;
        short py = 0;

        if (func_094FC8()) {
            if (func_094F68()) {
                Panel *panel = &D_002815B0;
                void *list;

                func_097710(panel->top, panel->left, panel->right, panel->bottom, 1);
                list = db_dlist.list;
                dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
                if (func_024988(4)) {
                    func_09B6D0(GetChunk(6)->texture, (float)panel->center_x - (float)D_0015FE98 * D_0015FEF8,
                                (float)panel->center_y + (float)D_0015FE9C * D_0015FEF8, D_0015FEF8 * 512.0f, D_0015FEF8 * 512.0f,
                                0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                } else {
                    func_09B6D0(GetChunk(6)->texture, (float)panel->center_x + (float)D_0015FE98 * D_0015FEF8,
                                (float)panel->center_y + (float)D_0015FE9C * D_0015FEF8, D_0015FEF8 * 512.0f, D_0015FEF8 * 512.0f,
                                0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
                    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
                }
                func_0B3940();
                func_0962B0(D_0015FF08, D_0015FF0C, &fx, &fy);
                func_0B35D0(&px, &py, fx, fy);
                func_0B3D80(px, py, 0xC, 0xA0000000, 0xFFFFFFFF);
                func_0976B8();
            }
        } else {
            func_098DA0(0xF0, 0x88, func_109980(0x1732));
        }
    }
    func_09CD18(0x20C, &rect, 0.0f);
    func_0994B0(rect.right, rect.bottom, func_109980(0x15EE));
    func_09CD18(0x20D, &rect, 0.0f);
    func_097ED0(rect.left, rect.bottom, func_109980(0x1681));
    func_09CC68(0x54C, 1);
    func_09CC68(0x54D, 1);
    DrawIcon(0x54C, 1.0f, 0.0f);
    DrawIcon(0x54D, 1.0f, 0.0f);
    func_09CD18(0x208, &rect, 0.0f);
    func_098168(rect.left, rect.bottom, func_109980(0x15EB), 0.9f, 0.9f);
    func_09CD18(0x209, &rect, 0.0f);
    func_098168(rect.left, rect.bottom, func_109980(0x15EA), 0.9f, 0.9f);
}
