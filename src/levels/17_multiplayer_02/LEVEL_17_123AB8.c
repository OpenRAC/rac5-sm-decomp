/* RAC5 role
 * Symbol: func_123AB8
 * Name: DrawUnlockPage
 * Kind: descriptive
 * Subsystem: Menu / Icon page
 * Confidence: medium
 * Behavior: Draws a gradient background and a title, then walks the slot
 *   table D_001AFFC8. For every slot it draws the icon and its text: the
 *   selected slot gets a frame whose colour pulses between two values when the
 *   panel is in state 3, and an unlocked slot gets a plain blue frame. The
 *   text is white when the entry is marked in either bit mask and grey
 *   otherwise.
 * Evidence: D_0019E0B0 keeps the two colours and the blend amount of the
 *   pulse, func_1215E0 returns the bit mask of unlocked entries, and
 *   func_09C2F0 returns the layout rectangle for an identifier. Which menu
 *   page this is has not been proven.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x123AB8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x123AB8 */
typedef struct {
    int icon;
    int frame;
    int pad8;
    int region;
} Slot;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rect;

typedef struct {
    char pad00[0x18];
    int text;
} Item;

typedef struct {
    Item *item;
    char pad04[0x1A0];
} Entry;

typedef struct {
    unsigned int from;
    unsigned int to;
    float amount;
} Pulse;

typedef struct {
    char pad00[0x1C];
    int seen;
} Unlocks;

typedef struct {
    char pad00[0xD0];
    int state;
} Panel;

extern Slot D_001AFFC8[];
extern Entry D_00192688[];
extern int *D_002D3D40;
extern int D_001B0540;
extern Pulse D_0019E0B0;
extern char D_001AC8B0[];
extern char D_001B0498[];
extern Unlocks D_001AF688;
extern void func_09A128(short left, short top, short right, short bottom, float scaleX, float scaleY, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern char *func_10E8A8(int key);
extern void func_11D6B8(char *object, char *ids, int mode, int *other);
extern void func_1215B8(void *value);
extern void func_0A89F0(char *panel);
extern Panel *func_0A8998(char *panel);
extern int func_1215E0(Unlocks *unlocks);
extern int func_09C2F0(unsigned int id, Rect *rect, float initial);
extern void func_09CFE8(int id, int a, int b, int c, float scaleX, float scaleY, float angle, unsigned int color, float depth);
extern void func_096848(unsigned int color);
extern unsigned int func_18A360(float value);
extern void func_09B138(int text, Rect *rect, unsigned int color);

static inline unsigned int LerpByte(unsigned int from, unsigned int to, float amount)
{
    return func_18A360(amount * (float)(int)(to - from) + (float)(int)from);
}

static inline unsigned int LerpColor(unsigned int from, unsigned int to, float amount)
{
    unsigned int color;

    color = LerpByte(from >> 24, to >> 24, amount) << 24;
    color |= LerpByte((from >> 16) & 0xFF, (to >> 16) & 0xFF, amount) << 16;
    color |= LerpByte((from >> 8) & 0xFF, (to >> 8) & 0xFF, amount) << 8;
    color |= LerpByte(from & 0xFF, to & 0xFF, amount);
    return color;
}

static inline int IsClear(int mask, int bit)
{
    return ((mask >> bit) & 1) == 0;
}

static inline int IsSet(int mask, int bit)
{
    return (mask >> bit) & 1;
}

static inline void DrawIcon(int id, int align, unsigned int color)
{
    func_09CFE8(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_123AB8(void)
{
    Rect rect;
    Panel *panel;
    int active;
    int unlocked;
    int i;
    int text;
    unsigned int color;

    active = 0;
    func_09A128(0, 0, 0x1E0, 0x110, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11D6B8(func_10E8A8(0x6F3), D_001AC8B0, 1, 0);
    func_1215B8(0);
    func_0A89F0(D_001B0498);
    panel = func_0A8998(D_001B0498);
    if (panel != 0)
        active = panel->state == 3;
    unlocked = func_1215E0(&D_001AF688);
    for (i = 0; D_001AFFC8[i].icon != 0; i++) {
        color = 0xFFFFFFFF;
        text = D_00192688[D_002D3D40[i]].item->text;
        func_09C2F0(D_001AFFC8[i].region, &rect, 0.0f);
        DrawIcon(D_001AFFC8[i].icon, 0, 0xFFFFFFFF);
        if (active && i == D_001B0540) {
            func_096848(LerpColor(IsClear(unlocked, i) ? D_0019E0B0.from : 0xFFFF0000, D_0019E0B0.to, D_0019E0B0.amount));
            DrawIcon(D_001AFFC8[i].frame, 4, 0xFFFFFFFF);
        } else if (IsSet(unlocked, i)) {
            func_096848(0xFFFF0000);
            DrawIcon(D_001AFFC8[i].frame, 4, 0xFFFFFFFF);
        }
        if (IsClear(D_001AF688.seen | unlocked, i))
            color = 0x80A0A0A0;
        func_09B138(text, &rect, color);
    }
}
