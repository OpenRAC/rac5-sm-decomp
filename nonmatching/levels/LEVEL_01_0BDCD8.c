/* USA LEVEL_01.REL:0x0BDCD8. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 2196 bytes against 2200.
 * First differing word at +0x8 in the linked body.
 * Reopen with the arrow flags and the meter rectangle kept live across the
 * draw calls in their original order.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

extern int D_001FCAC0, D_001FCAC4, D_001FCAC8, D_001FCACC, D_001FCAD0, D_001FCADC;
extern float D_001FCAE0;
extern MenuRect D_00328AD0, D_00328AE0;

extern void func_0AC4B0(short, short, short, short, unsigned int);
extern void func_0A8CA0(int);
extern int func_0AE658(unsigned int, int);
extern void func_0AEAA8(int, unsigned int, float);
extern int func_0AE708(int, void *, float);
extern int func_0A8680(void *);
extern int func_0A86B0(char *);
extern char *func_1324B0(int);
extern void func_0AA790(int, int, char *);
extern void func_0A9B58(int, int, char *, float, float);
extern void func_0AAA48(int, int, char *, float, float);
extern void func_0AB0F8(int, int, char *, float, float);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern void func_0A9128(unsigned short *);
extern int func_000270(int);
extern unsigned int func_0002D8(int);
extern unsigned int func_0004F8(int, unsigned int);
extern int func_000140(int, int);
extern unsigned int func_000108(int);
extern unsigned int func_000190(unsigned int);
extern void func_0AD550(int, void *, unsigned int);
extern void func_0A90A8(void);
extern void func_0A8860(MenuRect *, short, short);
extern int func_0A8928(float, int *);
extern void func_0AC540(float, float, float, short, short, short, short,
                        unsigned int, unsigned int, unsigned int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0BCE78(float, float);

void func_0BDCD8(void)
{
    MenuRect rect, clip, meter;
    char value[128];
    char *text;
    int left_arrow = 0;
    int right_arrow = 0;
    unsigned int selected;
    unsigned int color;
    unsigned int item_name;
    int group, cell, icon, title, meter_right, category;
    short x, y;

    func_0AC4B0(-16, -22, 512, 294, 0x4f100000);
    func_0AC4B0(-16, -18, 512, 290, 0x4f100000);
    func_0AC4B0(-16, -14, 512, 286, 0x4f100000);
    func_0AC4B0(-16, -10, 512, 282, 0x4f100000);
    func_0A8CA0(-1);

    func_0AE658(0x51f, 0);
    func_0AE658(0x520, 0);
    func_0AE658(0x525, 0);
    func_0AE658(0x523, 0);
    func_0AE658(0x524, 0);
    func_0AE658(0x522, 0);
    func_0AEAA8(0x28, 0xffffffff, 0.0f);

    func_0AE708(0x17b, &rect, 0.0f);
    x = func_0A8680(&rect);
    y = rect.bottom;
    text = func_1324B0(0x1c1);
    func_0AA790(x, y, text);

    func_0AE708(0x17c, &rect, 0.0f);
    x = rect.left;
    y = rect.bottom;
    text = func_1324B0(0x224);
    func_0A9B58(x, y, text, 1.0f, 1.0f);

    func_0AE708(0x17a, &rect, 0.0f);
    x = func_0A8680(&rect);
    y = rect.bottom;
    text = func_1324B0(0x318);
    func_0AAA48(x, y, text, 1.0f, 1.0f);

    func_0AE708(0x158, &rect, 0.0f);
    x = rect.right;
    y = rect.bottom;
    text = func_1324B0(0x1ca);
    func_0AB0F8(x, y, text, 1.0f, 1.0f);

    func_0AE658(0x51f, 1);
    func_0AE658(0x520, 1);
    func_0AE658(0x525, 1);
    func_0AE658(0x523, 1);
    func_0AE658(0x524, 1);
    func_0AE658(0x522, 1);
    func_0AE708(D_001FCAC8 + D_001FCAC4 * 7 + 0x15d, &D_00328AE0, 0.0f);
    cell = func_0A8680(&D_00328AE0);
    func_0AF400(0x51f, 1, cell, D_001FCAC0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    cell = func_0A8680(&D_00328AD0);
    func_0AF400(0x520, 1, cell - 9, D_001FCAC0, 0xffffffff, 1.05f, 1.0f, 0.0f, 0.0f);

    func_0AE708(0x179, &clip, 0.0f);
    func_0A9128((unsigned short *)&clip);
    func_0AF400(0x525, 1, 189 - D_001FCAD0, 138, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);

    for (group = 0; group < 4; ++group) {
        selected = func_0002D8(func_000270(group));
        for (cell = 1; cell < 8; ++cell) {
            func_0AE708(cell + group * 7 + 0x15c, &rect, 0.0f);
            rect.left -= D_001FCAD0;
            rect.right -= D_001FCAD0;
            category = func_000270(group);
            if (!func_0004F8(cell, category)) {
                func_0AD550(0x47, &rect, 0xff808080);
            } else {
                icon = 5;
                if (cell == selected)
                    icon = func_000140(cell, group);
                color = func_000108(cell);
                if (icon == 0x47)
                    color = 0xff808080;
                func_0AD550(icon, &rect, color);
                if (!left_arrow && rect.left < clip.left)
                    left_arrow = 1;
                else if (!right_arrow)
                    right_arrow = clip.right < rect.right;
            }

            if (left_arrow) {
                func_0A90A8();
                icon = func_0A86B0((char *)&rect);
                func_0AF400(0x523, 1, 27, icon, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
                func_0A9128((unsigned short *)&clip);
            }
            if (right_arrow) {
                func_0A90A8();
                icon = func_0A86B0((char *)&rect);
                func_0AF400(0x524, 1, 265, icon, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
                func_0A9128((unsigned short *)&clip);
            }
        }
    }

    func_0A90A8();
    item_name = func_000190(D_001FCAC8 + D_001FCADC + 1);
    title = 0;
    switch (D_001FCAC4) {
    case 0: title = 0x225; break;
    case 1: title = 0x226; break;
    case 2: title = 0x227; break;
    case 3: title = 0x228; break;
    }

    func_0AE708(0x156, &rect, 0.0f);
    x = func_0A8680(&rect);
    y = func_0A86B0((char *)&rect);
    text = func_1324B0(title);
    func_0AA790(x, y, text);
    cell = D_001FCAC8 + D_001FCADC + 1;
    category = func_000270(D_001FCAC4);
    if (func_0004F8(cell, category)) {
        func_0AE708(0x157, &rect, 0.0f);
        x = func_0A8680(&rect);
        y = func_0A86B0((char *)&rect);
        text = func_1324B0(item_name);
        func_0AA790(x, y, text);
    }

    func_0AE708(0x154, &rect, 0.0f);
    meter = rect;
    func_0AC4B0((short)rect.left, (short)rect.top, (short)rect.right, (short)rect.bottom, 0xff000000);
    func_0A8860(&meter, 2, 2);
    meter_right = func_0A8928((float)D_001FCACC / 100.0f, (int *)&meter);
    func_0AC540(1.0f, 1.0f, 0.0f, rect.left, rect.top, meter_right, rect.bottom,
                0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff);

    func_0AE708(0x155, &rect, 0.0f);
    text = func_1324B0(0x2b3);
    sprintf(value, text, D_001FCACC);
    func_0A8CA0(0xff000000);
    func_0A9B58((short)(rect.left + 1), (short)(rect.bottom - 2), value, 0.75f, 0.75f);
    func_0A8CA0(-1);
    func_0A9B58((short)rect.left, (short)(rect.bottom - 3), value, 0.75f, 0.75f);
    func_0AF400(0x522, 0, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0BCE78(D_001FCAE0, 0.0f);
}
