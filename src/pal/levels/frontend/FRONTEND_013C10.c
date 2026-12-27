/* RAC5 role
 * Symbol: func_013C10
 * Name: DrawSelectedMenuEntry
 * Kind: descriptive
 * Subsystem: Menus / Entry list
 * Confidence: medium
 * Behavior: Returns at once while a blocking flag is set. Otherwise draws
 *   the fade and, when the list is active, the title of the selected entry and
 *   a frame. Unless the text is hidden it then draws text by display mode:
 *   modes 1 and 2 place one string at the centre of a rectangle, and modes 3
 *   to 6 place two strings at the corners of two rectangles of the entry.
 *   The combined text width selects the scale for the pair.
 * Evidence: The entry table D_000301C0 has 0x18-byte records indexed by
 *   D_000301B8, and D_00030190 is the display mode. func_010018 fills the
 *   rectangle for an id and func_00B5E0 returns its centre; func_00D298,
 *   func_00C7A8 and func_00D948 draw the text. Which menu this list belongs to
 *   is not established.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0146A0
 */

/* FRONTEND.REL:0x0146A0 */
typedef struct { int f0, f4, f8, fC, f10, f14; } Rec;
typedef struct {
    int h0;
    int h4;
    int h8;
    unsigned short hC;
    char padE[2];
} Out;

extern int sprintf(char *, const char *, ...);
extern unsigned int func_00C4C8(char *);
extern char D_PAL_FE_000C85F0[];
extern int D_000301AC;
extern int D_0003018C;
extern int D_000301B8;
extern Rec D_000301C0[];
extern int D_00030198;
extern unsigned D_00030190;
extern unsigned short D_00030184;
extern unsigned short D_00030188;
extern char *D_000301A0;
extern char *D_000301A4;
extern char D_0012D230[];
extern char D_0012D268[];

extern void func_00ADF0(char *);
extern void func_00BAD0(int, float *);
extern void func_0101D8(int, int, int, int, unsigned, float);
extern void func_00B8F0(unsigned);
extern void func_00DD40(char *);
extern int func_010018(unsigned int, Out *, float);
extern int func_00B5E0(Out *);
extern void func_00D298(short, short, char *, float, float);
extern void func_00C7A8(short, short, char *, float, float);
extern void func_00D948(short, short, char *, float, float);

void func_013C10(void)
{
    Out o, right;
    char text[512];
    float scale;
    unsigned int width;

    if (D_000301AC)
        return;
    func_00ADF0(D_0012D230);
    func_00BAD0(2, 0);
    if (!D_0003018C)
        return;
    func_0101D8(D_000301C0[D_000301B8].f0, 0xEF, 0x87, D_000301C0[D_000301B8].f4, 0xFFFFFFFF, 0.0f);
    func_00B8F0(0xFFFFFFFF);
    func_00DD40(D_0012D268);
    if (D_00030198)
        return;
    switch (D_00030190) {
    case 2:
        func_010018(D_000301C0[D_000301B8].f10, &o, 0.0f);
        func_00D298(func_00B5E0(&o), o.hC + D_00030188, D_000301A4, 0.9f, 0.9f);
        break;
    case 1:
        func_010018(D_000301C0[D_000301B8].f10, &o, 0.0f);
        func_00D298(func_00B5E0(&o), o.hC + D_00030188, D_000301A0, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_010018(D_000301C0[D_000301B8].fC, &o, 0.0f);
        func_010018(D_000301C0[D_000301B8].f14, &right, 0.0f);
        width = right.h8 - o.h0 - 4;
        sprintf(text, D_PAL_FE_000C85F0, D_000301A0, D_000301A4);
        if (width < func_00C4C8(text))
            scale = 0.7f;
        func_00C7A8(o.h0 + D_00030184, o.hC + D_00030188, D_000301A0, scale, scale);
        func_010018(D_000301C0[D_000301B8].f14, &o, 0.0f);
        func_00D948(right.h8 + D_00030184, right.hC + D_00030188, D_000301A4, scale, scale);
        break;
    }
}
