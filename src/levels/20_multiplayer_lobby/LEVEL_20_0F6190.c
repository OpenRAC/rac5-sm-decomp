/* RAC5 role
 * Symbol: func_0F6190
 * Name: DrawUnlockPage
 * Kind: descriptive
 * Subsystem: Menu / Icon page
 * Confidence: medium
 * Behavior: Draws a gradient background and a title, then walks the slot
 *   table D_0011F070. For every slot it draws the icon and its text: the
 *   selected slot gets a frame whose colour pulses between two values when the
 *   panel is in state 3, and an unlocked slot gets a plain blue frame. The
 *   text is white when the entry is marked in either bit mask and grey
 *   otherwise.
 * Evidence: D_0010D190 keeps the two colours and the blend amount of the
 *   pulse, func_0F3CB8 returns the bit mask of unlocked entries, and
 *   func_0874F0 returns the layout rectangle for an identifier. Which menu
 *   page this is has not been proven.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F6190; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F6190 */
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

extern Slot D_0011F070[];
extern Entry D_00101768[];
extern int *D_00205F80;
extern int D_0011F5E8;
extern Pulse D_0010D190;
extern char D_0011B958[];
extern char D_0011F540[];
extern Unlocks D_0011E730;
extern void func_085328(short left, short top, short right, short bottom, float scaleX, float scaleY, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern char *func_0E2118(int key);
extern void func_0EFD90(char *object, char *ids, int mode, int *other);
extern void func_0F3C90(void *value);
extern void func_0939E0(char *panel);
extern Panel *func_093988(char *panel);
extern int func_0F3CB8(Unlocks *unlocks);
extern int func_0874F0(unsigned int id, Rect *rect, float initial);
extern void func_0881E8(int id, int a, int b, int c, float scaleX, float scaleY, float angle, unsigned int color, float depth);
extern void func_081A48(unsigned int color);
extern unsigned int func_0F9448(float value);
extern void func_086338(int text, Rect *rect, unsigned int color);

static inline unsigned int LerpByte(unsigned int from, unsigned int to, float amount)
{
    return func_0F9448(amount * (float)(int)(to - from) + (float)(int)from);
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
    func_0881E8(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0F6190(void)
{
    Rect rect;
    Panel *panel;
    int active;
    int unlocked;
    int i;
    int text;
    unsigned int color;

    active = 0;
    func_085328(0, 0, 0x1E0, 0x110, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_0EFD90(func_0E2118(0x6F3), D_0011B958, 1, 0);
    func_0F3C90(0);
    func_0939E0(D_0011F540);
    panel = func_093988(D_0011F540);
    if (panel != 0)
        active = panel->state == 3;
    unlocked = func_0F3CB8(&D_0011E730);
    for (i = 0; D_0011F070[i].icon != 0; i++) {
        color = 0xFFFFFFFF;
        text = D_00101768[D_00205F80[i]].item->text;
        func_0874F0(D_0011F070[i].region, &rect, 0.0f);
        DrawIcon(D_0011F070[i].icon, 0, 0xFFFFFFFF);
        if (active && i == D_0011F5E8) {
            func_081A48(LerpColor(IsClear(unlocked, i) ? D_0010D190.from : 0xFFFF0000, D_0010D190.to, D_0010D190.amount));
            DrawIcon(D_0011F070[i].frame, 4, 0xFFFFFFFF);
        } else if (IsSet(unlocked, i)) {
            func_081A48(0xFFFF0000);
            DrawIcon(D_0011F070[i].frame, 4, 0xFFFFFFFF);
        }
        if (IsClear(D_0011E730.seen | unlocked, i))
            color = 0x80A0A0A0;
        func_086338(text, &rect, color);
    }
}
