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

extern void *func_019500(void);
extern Window D_0012D268;
extern char D_0012D248[32];
extern unsigned int D_00030190, D_00030194, D_00030198;
extern int D_0003019C;
extern const char *D_000301A0, *D_000301A4;
extern unsigned int D_000301B0, D_000301B8;
extern WindowSize D_000301C0[];
extern int D_00030184, D_00030188;

extern void func_012108(int *, int, int);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_013F20(int, int);
extern int func_0145C8(int);
extern void func_00DD40(Window *);
extern int func_010018(int, Bounds *, float);
extern int func_00C4C8(void *);
extern int func_00B640(int *);
extern int func_00B5E0(Bounds *);
extern int func_00B610(void *);
extern int func_00B658(int *);
extern void func_00DC30(Window *, short, short, short, short, int);
extern void func_014118(unsigned int);

void func_014180(unsigned int mode, int x, int y, const char *text,
                 const char *line1, const char *line2)
{
    Bounds bounds;
    int changed = 0;

    func_012108(func_019500(), 3, 1);
    if (D_0012D268.text != text || strncmp(text, D_0012D248, 32) != 0) {
        changed = 1;
        func_013F20(x, y);
        strncpy(D_0012D248, text, 32);
    }

    if (D_0003019C != 0) {
        if (D_00030190 == mode && !changed) {
            goto done;
        }
    } else {
        func_0145C8(6);
    }

    {
        unsigned int saved_style = D_00030194;
        unsigned int saved_index = D_000301B0;
        D_0003019C = 1;
        D_00030198 = saved_style;
        D_000301A4 = line2;
        D_0012D268.text = text;
        D_000301B8 = saved_index;
        D_000301B0 = 0;
        D_00030190 = mode;
        D_000301A0 = line1;
    }

    {
        int first = 1;
        int finished = 0;

        do {
            unsigned int fits = 0;

            if (!first) {
                D_0012D268.flags |= 0x20;
                func_00DD40(&D_0012D268);
                D_0012D268.flags &= ~0x20U;
            }

            if (D_000301B8 < 5) {
                unsigned int required = 0;
                int first_width;
                int second_width;

                func_010018(D_000301C0[D_000301B8].resource, &bounds, 0.0f);
                switch (D_00030190) {
                case 0:
                    break;
                case 1:
                case 2:
                    required = func_00C4C8((void *)D_000301A0) + 16;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    first_width = func_00C4C8((void *)D_000301A0);
                    second_width = func_00C4C8((void *)D_000301A4);
                    required = first_width + second_width + 16;
                    break;
                }
                fits = required >= (unsigned int)func_00B640(bounds.edges);
            }

            if (!first) {
                if (!fits && D_0012D268.bottom > D_0012D268.limit) {
                    goto finish_layout;
                }
                if (D_000301B8 >= 5) {
                    goto finish_layout;
                }
                ++D_000301B8;
            }

            {
                short center_x, center_y, width, height;

                func_010018(D_000301C0[D_000301B8].resource, &bounds, 0.0f);
                first = 0;
                D_00030184 = x - func_00B5E0(&bounds);
                D_00030188 = y - func_00B610(&bounds);
                bounds.edges[LEFT] += D_00030184;
                bounds.edges[RIGHT] += D_00030184;
                bounds.edges[TOP] += D_00030188;
                bounds.edges[BOTTOM] += D_00030188;

                center_x = func_00B5E0(&bounds);
                center_y = func_00B610(&bounds);
                width = func_00B640(bounds.edges);
                height = func_00B658(bounds.edges);
                func_00DC30(&D_0012D268, center_x, center_y, width, height, 0x40602020);
                D_0012D268.text = text;
                goto next_layout;
            }
finish_layout:
            finished = 1;
next_layout:
            ;
        } while (!finished && D_000301B8 < 5);
    }

    if (mode == 2) {
        D_000301A4 = line1;
    }
    func_0145C8(6);

done:
    D_0012D268.text = text;
    func_014118(2);
}
