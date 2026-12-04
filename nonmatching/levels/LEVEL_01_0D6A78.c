/*
 * USA LEVEL_01.REL, func_0D6A78.
 * 692 retail bytes, 684 linked bytes, first difference at +0x28 on the GNU EE trial route.
 * Reopen when the common draw-call join and the renderer argument types are confirmed.
 */

struct DrawRow {
    unsigned int index;
    int reference;
    unsigned int unused08;
    unsigned int primary_bounds;
    unsigned int centered_bounds;
    unsigned int secondary_bounds;
};

extern int D_00206674;
extern int D_00206654;
extern unsigned int D_00206680;
extern int D_00206660;
extern unsigned int D_00206658;
extern int D_0020664C;
extern int D_00206650;
extern const unsigned char *D_00206668;
extern const unsigned char *D_0020666C;
extern struct DrawRow D_00206688[];
extern char D_0032D0C0[];
extern char D_0032D0F8[];

extern void func_0A6280(void *);
extern void func_0A8E80(int, float *);
extern void func_0CA018(unsigned char);
extern void func_0AE938(unsigned int, int, int, int, int, float);
extern void func_0A8CA0(int);
extern void func_0AB500(void *);
extern int func_0AE708(float, unsigned int, int *);
extern int func_0A8680(int *);
extern void func_0AAA48(short, short, const unsigned char *, float, float);
extern void func_0A9B58(short, short, const unsigned char *, float, float);
extern void func_0AB0F8(short, short, const unsigned char *, float, float);

void func_0D6A78(void)
{
    int bounds[4];
    short x;
    short y;

    if (D_00206674)
        return;

    func_0A6280(D_0032D0C0);
    func_0A8E80(2, 0);
    if (!D_00206654)
        return;

    func_0CA018(20);
    func_0AE938(D_00206688[D_00206680].index, 239, 135,
                D_00206688[D_00206680].reference, -1, 0.0f);
    func_0A8CA0(-1);
    func_0AB500(D_0032D0F8);

    if (D_00206660)
        return;

    switch (D_00206658) {
    case 2:
        func_0AE708(0.0f, D_00206688[D_00206680].centered_bounds, bounds);
        x = func_0A8680(bounds);
        y = bounds[3] + D_00206650;
        func_0AAA48(x, y, D_0020666C, 0.9f, 0.9f);
        break;
    case 1:
        func_0AE708(0.0f, D_00206688[D_00206680].centered_bounds, bounds);
        x = func_0A8680(bounds);
        y = bounds[3] + D_00206650;
        func_0AAA48(x, y, D_00206668, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0AE708(0.0f, D_00206688[D_00206680].primary_bounds, bounds);
        func_0A9B58(bounds[0] + D_0020664C, bounds[3] + D_00206650,
                    D_00206668, 0.9f, 0.9f);
        func_0AE708(0.0f, D_00206688[D_00206680].secondary_bounds, bounds);
        func_0AB0F8(bounds[2] + D_0020664C, bounds[3] + D_00206650,
                    D_0020666C, 0.9f, 0.9f);
        break;
    }
}
