/* RAC5 role
 * Symbol: func_125110
 * Name: DrawWeaponPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menus
 * Confidence: medium
 * Behavior: Draws a multiplayer menu page that lists weapons. After the
 *   background, the title and the page header, it walks the table D_001BDBD8
 *   until an empty entry: it draws the frame of the entry, a marker for the
 *   selected one in a pulsing color, or a marker in blue for one that is in
 *   the used set, and then the icon of the weapon. The icon is dimmed when
 *   neither the options mask nor the used set contains the entry.
 * Evidence: D_002E2BC0 maps each row to a weapon of the table at D_001A0208,
 *   D_001BE0C0 is the selected index that the pad handler of the neighbouring
 *   page changes, and the color mix works on the four bytes of two colors with
 *   the fraction in D_001ABC30. The exact title text and the meaning of the
 *   used set are not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x125110; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x125110 */
typedef struct {
    int frame;
    int marker;
    int pad8;
    int label;
} MenuItem;

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} TextRect;

typedef struct {
    unsigned int from;
    unsigned int to;
    float fraction;
} MenuColors;

typedef struct {
    char pad00[0x1C];
    int options;
} Settings;

typedef struct {
    char pad00[0x18];
    int icon;
} Weapon;

typedef struct {
    Weapon *weapon;
    char pad04[0x1A4 - 4];
} WeaponRow;

extern WeaponRow D_001A0208[];
extern MenuColors D_001ABC30;
extern int D_001BA420[];
extern Settings D_001BD208;
extern MenuItem D_001BDBD8[];
extern unsigned int D_001BE0C0;
extern int *D_002E2BC0;

extern char *func_10F9D0(int key);
extern void func_11E5F8(char *title, int *options, int enabled, int *alt);
extern void func_09A4C0(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_1224F8(int a);
extern int func_122520(Settings *settings);
extern int func_09C688(int item, TextRect *rect, float offset);
extern void func_09D380(int item, int flags, int x, int y,
                        float scale_x, float scale_y, float offset_x,
                        unsigned int color, float offset_y);
extern void func_096BE0(unsigned int color);
extern void func_09B4D0(int icon, TextRect *rect, unsigned int color);
extern unsigned int func_197EE0(float value);

static __inline__ unsigned int MixByte(unsigned int from, unsigned int to, float t)
{
    return func_197EE0(t * (float)(int)(to - from) + (float)(int)from);
}

static __inline__ unsigned int MixColor(unsigned int from, unsigned int to, float t)
{
    unsigned int color;

    color = MixByte(from >> 24, to >> 24, t) << 24;
    color |= MixByte((from >> 16) & 0xFF, (to >> 16) & 0xFF, t) << 16;
    color |= MixByte((from >> 8) & 0xFF, (to >> 8) & 0xFF, t) << 8;
    color |= MixByte(from & 0xFF, to & 0xFF, t);
    return color;
}

static __inline__ int IsFree(int used, int index)
{
    return ((used >> index) & 1) == 0;
}

static __inline__ void DrawSprite(int item, int flags)
{
    func_09D380(item, flags, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_125110(void)
{
    TextRect rect;
    unsigned int i;
    int used;

    func_09A4C0(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11E5F8(func_10F9D0(0xA0C), D_001BA420, 1, 0);
    func_1224F8(0);
    used = func_122520(&D_001BD208);
    for (i = 0; D_001BDBD8[i].frame != 0; i++) {
        unsigned int color = 0xFFFFFFFF;
        int icon = D_001A0208[D_002E2BC0[i]].weapon->icon;

        func_09C688(D_001BDBD8[i].label, &rect, 0.0f);
        DrawSprite(D_001BDBD8[i].frame, 0);
        if (i == D_001BE0C0) {
            unsigned int from;

            if (IsFree(used, i))
                from = D_001ABC30.from;
            else
                from = 0xFFFF0000;
            func_096BE0(MixColor(from, D_001ABC30.to, D_001ABC30.fraction));
            DrawSprite(D_001BDBD8[i].marker, 4);
        } else if ((used >> i) & 1) {
            func_096BE0(0xFFFF0000);
            DrawSprite(D_001BDBD8[i].marker, 4);
        }
        if (IsFree(D_001BD208.options | used, i))
            color = 0x80A0A0A0;
        func_09B4D0(icon, &rect, color);
    }
}
