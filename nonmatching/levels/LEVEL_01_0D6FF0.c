/* USA REL, pinned GNU EE compiler and linker.
 * Linked text 984/984 bytes, 15 differing words, first difference +0x10C.
 * All seven packed switch entries match in the isolated link.
 * Revisit the selected index across the first draw check and the lifetime of
 * the measured fit result. The startup branch and adjustment tail now match.
 */
enum { LEFT, TOP, RIGHT, BOTTOM };

typedef struct {
    int edges[4];
} Bounds;

typedef struct {
    int left, top, right, bottom;
    short field10, field12;
    const char *text;
    int field18, field1c;
    unsigned int flags;
    char field24, field25;
    short limit;
} Window;

typedef struct {
    int field00;
    int resource;
    int fields08[4];
} WindowSize;

extern int D_001FCA30[];
extern Window D_0032D0F8;
extern char D_0032D0D8[32];
extern unsigned int D_00206658, D_0020665C, D_00206660;
extern int D_00206664;
extern const char *D_00206668, *D_0020666C;
extern unsigned int D_00206678, D_00206680;
extern WindowSize D_00206688[];
extern int D_0020664C, D_00206650;

extern void func_0B2BE8(int *, int, int);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_0D6D90(int, int);
extern int func_0B6020(int);
extern void func_0AB500(Window *);
extern int func_0AE708(int, Bounds *, float);
extern int func_0A9878(void *);
extern int func_0A86E0(int *);
extern int func_0A8680(Bounds *);
extern int func_0A86B0(void *);
extern int func_0A8798(int *);
extern void func_0AB3E0(Window *, short, short, short, short, int);
extern void func_0D6F88(unsigned int);

void func_0D6FF0(unsigned int mode, int x, int y, const char *text,
                 const char *line1, const char *line2)
{
    Bounds bounds;
    int changed = 0;

    func_0B2BE8(D_001FCA30, 3, 1);
    if (D_0032D0F8.text != text || strncmp(text, D_0032D0D8, 32) != 0) {
        changed = 1;
        func_0D6D90(x, y);
        strncpy(D_0032D0D8, text, 32);
    }

    if (D_00206664 != 0) {
        if (D_00206658 == mode && !changed) {
            goto done;
        }
    } else {
        func_0B6020(6);
    }

    {
        unsigned int saved_style = D_0020665C;
        unsigned int saved_index = D_00206678;
        D_00206664 = 1;
        D_00206660 = saved_style;
        D_0020666C = line2;
        D_0032D0F8.text = text;
        D_00206680 = saved_index;
        D_00206678 = 0;
        D_00206658 = mode;
        D_00206668 = line1;
    }

    {
        int first = 1;
        int finished = 0;

        do {
            unsigned int fits = 0;

            if (!first) {
                D_0032D0F8.flags |= 0x20;
                func_0AB500(&D_0032D0F8);
                D_0032D0F8.flags &= ~0x20U;
            }

            if (D_00206680 < 5) {
                unsigned int required = 0;
                int first_width;
                int second_width;

                func_0AE708(D_00206688[D_00206680].resource, &bounds, 0.0f);
                switch (D_00206658) {
                case 0:
                    break;
                case 1:
                case 2:
                    required = func_0A9878((void *)D_00206668) + 16;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    first_width = func_0A9878((void *)D_00206668);
                    second_width = func_0A9878((void *)D_0020666C);
                    required = first_width + second_width + 16;
                    break;
                }
                fits = required >= (unsigned int)func_0A86E0(bounds.edges);
            }

            if (!first) {
                if (!fits && D_0032D0F8.bottom > D_0032D0F8.limit) {
                    goto finish_layout;
                }
                if (D_00206680 >= 5) {
                    goto finish_layout;
                }
                ++D_00206680;
            }

            {
                short center_x, center_y, width, height;

                func_0AE708(D_00206688[D_00206680].resource, &bounds, 0.0f);
                first = 0;
                D_0020664C = x - func_0A8680(&bounds);
                D_00206650 = y - func_0A86B0(&bounds);
                bounds.edges[LEFT] += D_0020664C;
                bounds.edges[RIGHT] += D_0020664C;
                bounds.edges[TOP] += D_00206650;
                bounds.edges[BOTTOM] += D_00206650;

                center_x = func_0A8680(&bounds);
                center_y = func_0A86B0(&bounds);
                width = func_0A86E0(bounds.edges);
                height = func_0A8798(bounds.edges);
                func_0AB3E0(&D_0032D0F8, center_x, center_y, width, height, 0x40602020);
                D_0032D0F8.text = text;
                goto next_layout;
            }
finish_layout:
            finished = 1;
next_layout:
            ;
        } while (!finished && D_00206680 < 5);
    }

    if (mode == 2) {
        D_0020666C = line1;
    }
    func_0B6020(6);

done:
    D_0032D0F8.text = text;
    func_0D6F88(2);
}
