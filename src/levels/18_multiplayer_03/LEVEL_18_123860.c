/* RAC5 role
 * Symbol: func_123860
 * Name: DrawWeaponPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Menus
 * Confidence: medium
 * Behavior: Draws a multiplayer menu page that lists weapons. After the
 *   background, the title and the page header, it walks the table D_001BDEE0
 *   until an empty entry: it draws the frame of the entry, a marker for the
 *   selected one in a pulsing color, or a marker in blue for one that is in
 *   the used set, and then the icon of the weapon. The icon is dimmed when
 *   neither the options mask nor the used set contains the entry.
 * Evidence: D_002E2DC0 maps each row to a weapon of the table at D_001A0508,
 *   D_001BE3C8 is the selected index that the pad handler of the neighbouring
 *   page changes, and the color mix works on the four bytes of two colors with
 *   the fraction in D_001ABF30. The exact title text and the meaning of the
 *   used set are not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x123860; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x123860 */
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

extern WeaponRow D_001A0508[];
extern MenuColors D_001ABF30;
extern int D_001BA728[];
extern Settings D_001BD510;
extern MenuItem D_001BDEE0[];
extern unsigned int D_001BE3C8;
extern int *D_002E2DC0;

extern char *func_10DFE0(int key);
extern void func_11CD48(char *title, int *options, int enabled, int *alt);
extern void func_099C40(float scale_x, float scale_y, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_120C48(int a);
extern int func_120C70(Settings *settings);
extern int func_09BE08(int item, TextRect *rect, float offset);
extern void func_09CB00(int item, int flags, int x, int y,
                        float scale_x, float scale_y, float offset_x,
                        unsigned int color, float offset_y);
extern void func_096360(unsigned int color);
extern void func_09AC50(int icon, TextRect *rect, unsigned int color);
extern unsigned int func_1981B8(float value);

static __inline__ unsigned int MixByte(unsigned int from, unsigned int to, float t)
{
    return func_1981B8(t * (float)(int)(to - from) + (float)(int)from);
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
    func_09CB00(item, flags, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_123860(void)
{
    TextRect rect;
    unsigned int i;
    int used;

    func_099C40(1.0f, 1.0f, 0, 0, 480, 272, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11CD48(func_10DFE0(0xA0C), D_001BA728, 1, 0);
    func_120C48(0);
    used = func_120C70(&D_001BD510);
    for (i = 0; D_001BDEE0[i].frame != 0; i++) {
        unsigned int color = 0xFFFFFFFF;
        int icon = D_001A0508[D_002E2DC0[i]].weapon->icon;

        func_09BE08(D_001BDEE0[i].label, &rect, 0.0f);
        DrawSprite(D_001BDEE0[i].frame, 0);
        if (i == D_001BE3C8) {
            unsigned int from;

            if (IsFree(used, i))
                from = D_001ABF30.from;
            else
                from = 0xFFFF0000;
            func_096360(MixColor(from, D_001ABF30.to, D_001ABF30.fraction));
            DrawSprite(D_001BDEE0[i].marker, 4);
        } else if ((used >> i) & 1) {
            func_096360(0xFFFF0000);
            DrawSprite(D_001BDEE0[i].marker, 4);
        }
        if (IsFree(D_001BD510.options | used, i))
            color = 0x80A0A0A0;
        func_09AC50(icon, &rect, color);
    }
}
