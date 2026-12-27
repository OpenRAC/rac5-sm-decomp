/* RAC5 role
 * Symbol: func_124808
 * Name: DrawOptionsSliders
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Draws the options menu with heading 0x19C2 and two gradient bars proportional
 *   to the current settings.
 * Evidence: The rectangles for 0x10C and 0x106 are inset by one pixel and their widths
 *   are scaled by the respective values divided by 255.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x125A48
 */
typedef struct {
    int x;
    int y;
    int r;
    int h;
} Rect;

typedef struct {
    char pad_00[0x18];
    int gauge_a;
    int gauge_b;
} Gauge;

extern Gauge *D_001950B4;
extern char D_001B09F0[];
extern char D_001AC8D0[];

extern void func_09A128(float sx, float sy, float z, short x, short y, short w, short h, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A89F0(char *s);
extern char *func_10E8A8(int id);
extern void func_11D6B8(char *text, char *font, int a, int b);
extern void func_09C2F0(int id, Rect *r, float f);
extern void func_096418(Rect *r, int a, int b);
extern int func_096268(Rect *r);

void func_124808(void)
{
    Rect r;
    int v;
    int d;

    func_09A128(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    func_0A89F0(D_001B09F0);
    func_11D6B8(func_10E8A8(0x19C2), D_001AC8D0, 1, 0);
    func_09C2F0(0x10C, &r, 0.0f);
    func_096418(&r, 1, 1);
    v = func_096268(&r);
    d = (short)(int)((float)v * ((float)D_001950B4->gauge_a / 255.0f));
    r.x = r.x + 1;
    r.r = r.x - 1 + d + 1;
    func_09A128(1.0f, 1.0f, 0.0f, r.x, r.y, r.r, r.h, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);
    func_09C2F0(0x106, &r, 0.0f);
    func_096418(&r, 1, 1);
    v = func_096268(&r);
    d = (short)(int)((float)v * ((float)D_001950B4->gauge_b / 255.0f));
    r.x = r.x + 1;
    r.r = r.x - 1 + d + 1;
    func_09A128(1.0f, 1.0f, 0.0f, r.x, r.y, r.r, r.h, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);
}
