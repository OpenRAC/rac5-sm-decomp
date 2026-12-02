/* USA REL, pinned compiler and linker.
 * 948/984 text bytes, first difference 0x0.
 * Packed table first difference 0x0.
 * Revisit the caller-owned text and coordinate values live across the frontend setup getter.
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
    Window *window = &D_0012D268;
    int changed = 0;

    func_012108(func_019500(), 3, 1);
    if (window->text != text || strncmp(text, D_0012D248, 32) != 0) {
        changed = 1;
        func_013F20(x, y);
        strncpy(D_0012D248, text, 32);
    }

    if (D_0003019C == 0) {
        func_0145C8(6);
    } else if (D_00030190 == mode && !changed) {
        goto done;
    }

    D_0003019C = 1;
    D_00030198 = D_00030194;
    D_000301B8 = D_000301B0;
    D_00030190 = mode;
    D_000301B0 = 0;
    D_000301A0 = line1;
    D_000301A4 = line2;
    window->text = text;

    {
        int first = 1;
        int finished = 0;

        do {
            unsigned int fits = 0;

            if (!first) {
                window->flags |= 0x20;
                func_00DD40(window);
                window->flags &= ~0x20U;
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
                if ((fits || window->bottom <= window->limit) && D_000301B8 < 5) {
                    ++D_000301B8;
                } else {
                    finished = 1;
                }
            }
            if (!finished) {
                short center_x, center_y, width, height;

                first = 0;
                func_010018(D_000301C0[D_000301B8].resource, &bounds, 0.0f);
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
                func_00DC30(window, center_x, center_y, width, height, 0x40602020);
                window->text = text;
            }
        } while (!finished && D_000301B8 < 5);
    }

    if (mode == 2) {
        D_000301A4 = line1;
    }
    func_0145C8(6);

done:
    window->text = text;
    func_014118(2);
}
