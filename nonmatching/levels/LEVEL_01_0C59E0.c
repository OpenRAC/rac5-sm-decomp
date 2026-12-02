/* USA LEVEL_01.REL:0x0C59E0. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1276 bytes against 1304.
 * First differing word at +0x8 in the linked body.
 * Reopen with the db_dlist load and all three clamp calls at their original
 * offsets. Retain the packed texture-table base and addend.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    short x0;
    short pad02;
    short y0;
    short pad06;
    short x1;
    short pad0a;
    short y1;
    short pad0e;
    int x, y;
} PlotArea;

typedef struct {
    char pad[0x54];
    void *display;
} DisplayLists;

typedef struct {
    char pad[0x1c6c];
    int name_id;
} Profile;

extern DisplayLists db_dlist;
extern Profile *D_001F3FAC;
extern PlotArea D_0032B9F0;
typedef struct {
    char pad[0x61800];
    void *texture;
} TextureTable;

extern TextureTable D_002B3D30;
extern int D_00200B18, D_00200B1C;
extern float D_00200B78, D_00200B88, D_00200B8C;

extern void func_0AC4B0(short, short, short, short, unsigned int);
extern int func_0AE658(unsigned int, int);
extern void func_0AEAA8(int, unsigned int, float);
extern int func_0AE708(int, void *, float);
extern void func_0A8CA0(int);
extern int func_0A69B8(void);
extern long long func_0A6958(void);
extern char *func_131F48(int, int);
extern int func_0A8680(void *);
extern char *func_1324B0(int);
extern void func_0AA790(int, int, char *);
extern void func_0A8CB0(unsigned char);
extern void func_0A9100(unsigned int, unsigned int, unsigned int, unsigned int);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern int func_02A3F0(unsigned int);
extern void func_0AD0C0(void *, short, short, unsigned short, unsigned short,
                        unsigned short, unsigned short, unsigned short, unsigned short, int);
extern void func_0C5490(void);
extern void func_0A7CA0(float, float, float *, float *);
extern void func_0C5120(short *, short *, float, float);
extern void func_0C58D0(short, short);
extern void func_0A90A8(void);
extern void func_0AAEA0(int, int, char *);
extern void func_0A98C0(int, int, char *);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);

void func_0C59E0(void)
{
    MenuRect rect;
    char *text;
    short x, y;
    float plot_x, plot_y;
    float scale;
    unsigned short side;
    void *display;

    func_0AC4B0(0, 0, 480, 272, 0xff100000);
    func_0AE658(0x54c, 0);
    func_0AE658(0x54d, 0);
    func_0AEAA8(0x37, 0xffffffff, 0.0f);
    func_0AE708(0x20a, &rect, 0.0f);
    func_0AC4B0((short)rect.left, (short)rect.top, (short)rect.right,
                (short)rect.bottom, 0xff8c6f48);
    func_0A8CA0(-1);
    func_0AE708(0x20b, &rect, 0.0f);
    if (func_0A69B8()) {
        text = func_131F48(D_001F3FAC->name_id, 0);
        if (text) {
            func_0A8CB0(0);
            x = (short)func_0A8680(&rect);
            func_0AA790(x, (short)rect.bottom, text);
            func_0A8CB0(1);
        } else {
            x = (short)func_0A8680(&rect);
            y = (short)rect.bottom;
            text = func_1324B0(0x1bc);
            func_0AA790(x, y, text);
        }
    }

    x = 0;
    y = 0;
    plot_x = 0.0f;
    plot_y = 0.0f;
    if (!func_0A69B8()) {
        text = func_1324B0(0x301);
        func_0AA790(240, 136, text);
    } else if (func_0A6958()) {
        func_0A9100((unsigned short)D_0032B9F0.y0, (unsigned short)D_0032B9F0.x0,
                    (unsigned short)D_0032B9F0.x1, (unsigned short)D_0032B9F0.y1);
        display = db_dlist.display;
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(display, 1, 1);
        if (func_02A3F0(4)) {
            scale = D_00200B78;
            side = (unsigned short)(int)(scale * 512.0f);
            func_0AD0C0(D_002B3D30.texture, (short)(int)((float)D_0032B9F0.x - (float)D_00200B18 * scale),
                        (short)(int)((float)D_0032B9F0.y + (float)D_00200B1C * scale),
                        side, side, 0x1ff, 0, 0, 0x1ff, -1);
            dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(display, 0, 0);
        } else {
            scale = D_00200B78;
            side = (unsigned short)(int)(scale * 512.0f);
            func_0AD0C0(D_002B3D30.texture, (short)(int)((float)D_0032B9F0.x + (float)D_00200B18 * scale),
                        (short)(int)((float)D_0032B9F0.y + (float)D_00200B1C * scale),
                        side, side, 0, 0, 0x1ff, 0x1ff, -1);
            dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(display, 0, 0);
        }
        func_0C5490();
        func_0A7CA0(D_00200B88, D_00200B8C, &plot_x, &plot_y);
        func_0C5120(&x, &y, plot_x, plot_y);
        func_0C58D0(x, y);
        func_0A90A8();
    }

    func_0AE708(0x20c, &rect, 0.0f);
    x = (short)rect.right;
    y = (short)rect.bottom;
    text = func_1324B0(0x1bd);
    func_0AAEA0(x, y, text);
    func_0AE708(0x20d, &rect, 0.0f);
    x = (short)rect.left;
    y = (short)rect.bottom;
    text = func_1324B0(0x250);
    func_0A98C0(x, y, text);

    func_0AE658(0x54c, 1);
    func_0AE658(0x54d, 1);
    func_0AF400(0x54c, 0, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AF400(0x54d, 0, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);

    func_0AE708(0x208, &rect, 0.0f);
    x = (short)rect.left;
    y = (short)rect.bottom;
    text = func_1324B0(0x1ba);
    func_0A98C0(x, y, text);
    func_0AE708(0x209, &rect, 0.0f);
    text = func_1324B0(0x1b9);
    func_0A98C0((short)rect.left, (short)rect.bottom, text);
}
