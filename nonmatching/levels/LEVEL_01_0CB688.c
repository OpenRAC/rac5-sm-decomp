/* USA LEVEL_01.REL:0x0CB688. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1676 bytes against 1716.
 * First differing word at +0x8 in the linked body.
 * Reopen with the progress-width clamp and the paired loops scheduled like the
 * original. Check the level-specific item helpers before adding bindings.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    char pad0[0x18];
    int icon;
    char pad1[4];
    unsigned int max_progress;
} ItemText;

typedef struct {
    char pad0[0x3c];
    unsigned int kind;
    char pad1[4];
    unsigned int progress;
} ItemState;

extern unsigned int D_00201604, D_00201608;
extern int D_0020160C, D_00201610, D_00201614;
extern int D_00201618[8], D_00201698[3][6], D_00235238;
extern char D_00201648[], D_00201670[], D_00235140[];

extern int func_0AE658(unsigned int, int);
extern void func_0AEAA8(int, unsigned int, float);
extern int func_0B2AB8(char *);
extern void func_0A8C90(unsigned int);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern void func_0A8CA0(int);
extern int func_0AE708(int, void *, float);
extern int func_0A8680(void *);
extern char *func_1324B0(int);
extern void func_0AAA48(int, int, char *, float, float);
extern void func_0A9B58(int, int, char *, float, float);
extern void func_0AB0F8(int, int, char *, float, float);
extern void func_0AA790(int, int, char *);
extern void func_0A98C0(int, int, char *);
extern int func_024EC8(int, int);
extern int func_024EF0(int, int);
extern int func_024628(int, int);
extern char *func_024670(unsigned int, int);
extern int func_024560(unsigned int, int);
extern long long func_024728(int, int);
extern void func_0A8CB0(unsigned char);
extern void func_023E08(void *, char *, int, unsigned int, int);
extern void func_132300(unsigned char *, unsigned int);
extern void func_0AD550(int, void *, unsigned int);
extern void func_0AC540(float, float, float, short, short, short, short,
                        unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CB688(void)
{
    MenuRect rect;
    char line[128];
    ItemText *item;
    ItemState *state;
    char *text;
    unsigned int row, col, color;
    int cursor, profile_cursor, id;
    short x, y, width;

    profile_cursor = D_0020160C + D_00201610 * 6 + 0x425;
    cursor = D_00201604 + D_00201608 * 6 + 0x403;
    id = D_00201698[D_00201608][D_00201604];
    func_0AE658(cursor, 0);
    func_0AE658(D_00201614 + 0x414, 0);
    func_0AEAA8(0x3f, 0xffffffff, 0.0f);
    func_0AE658(cursor, 1);
    func_0AE658(D_00201614 + 0x414, 1);
    func_0A8C90(func_0B2AB8(D_00201648));
    func_0AF400(cursor, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A8CA0(-1);

    func_0AE708(0x23a, &rect, 0.0f);
    x = func_0A8680(&rect);
    y = rect.bottom;
    text = func_1324B0(0x1fb);
    func_0AAA48(x, y, text, 0.75f, 0.75f);

    func_0AE708(0x268, &rect, 0.0f);
    x = rect.left;
    y = rect.bottom;
    text = func_1324B0(0x1fa);
    func_0A9B58(x, y, text, 0.75f, 0.75f);

    func_0AE708(0x266, &rect, 0.0f);
    x = rect.right;
    y = rect.bottom;
    text = func_1324B0(0x1ca);
    func_0AB0F8(x, y, text, 0.75f, 0.75f);

    func_0AE708(0x265, &rect, 0.0f);
    x = func_0A8680(&rect);
    y = rect.bottom;
    text = func_1324B0(0x1c2);
    func_0AA790(x, y, text);

    if (id && func_024EC8(id, -1) && !func_024EF0(id, -1)) {
        state = (ItemState *)func_024628(id, D_00235238);
        item = (ItemText *)func_024670(id, -1);
        if (state && item) {
            func_0AE708(0x267, &rect, 0.0f);
            if (func_024560(id, -1)) {
                func_0A8CA0(-119);
                func_0A8CB0(0);
            }
            func_023E08(D_00235140, line, id, state->kind, sizeof(line));
            func_132300((unsigned char *)line, 64);
            func_0A98C0((short)rect.left, (short)rect.bottom, line);
            if (func_024560(id, -1)) {
                func_0A8CA0(-1);
                func_0A8CB0(1);
            }
        }
    }

    for (row = 0; row < 3; ++row) {
        for (col = 0; col < 6; ++col) {
            id = D_00201698[row][col];
            if (id && (item = (ItemText *)func_024670(id, -1)) &&
                func_024EC8(id, -1) && !func_024EF0(id, -1)) {
                func_0AE708(0x23b + row * 6 + col, &rect, 0.0f);
                color = 0xffffffff;
                if (col == D_00201604 && row == D_00201608)
                    color = func_0B2AB8(D_00201670);
                func_0AD550(item->icon, &rect, color);

                if (func_024728(id, -1)) {
                    state = (ItemState *)func_024628(id, D_00235238);
                    width = (short)((state->progress * 25) / item->max_progress);
                    if (width < 0)
                        width = 0;
                    else if (width > 25)
                        width = 25;
                    func_0AC540(1.0f, 1.0f, 0.0f, (short)(rect.left + 7),
                                (short)(rect.top + 36), (short)(rect.left + width + 7),
                                (short)(rect.top + 38), 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff);
                } else {
                    func_0AC540(1.0f, 1.0f, 0.0f, (short)(rect.left + 7),
                                (short)(rect.top + 36), (short)(rect.left + 32),
                                (short)(rect.top + 38), 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff);
                }
            }
        }
    }

    if (D_0020160C >= 0) {
        func_0AE658(profile_cursor, 1);
        color = func_0B2AB8(D_00201670);
        func_0AF400(profile_cursor, 2, 0, 0, color, 1.0f, 1.0f, 0.0f, 0.0f);
        func_0AE658(profile_cursor, 0);
    }
    color = func_0B2AB8(D_00201670);
    func_0AF400(D_00201614 + 0x414, 2, 0, 0, color, 1.0f, 1.0f, 0.0f, 0.0f);
    for (col = 0; col < 8; ++col) {
        item = (ItemText *)func_024670(D_00201618[col], -1);
        if (item) {
            func_0AE708(0x24d + col * 3, &rect, 0.0f);
            func_0AD550(item->icon, &rect, 0xffffffff);
        }
    }
}
