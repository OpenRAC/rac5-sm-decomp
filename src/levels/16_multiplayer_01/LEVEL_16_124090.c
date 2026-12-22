/* RAC5 role
 * Symbol: func_124090
 * Name: DrawUnlockPage
 * Kind: descriptive
 * Subsystem: Menu / Icon page
 * Confidence: medium
 * Behavior: Draws a gradient background and a title, then walks the slot
 *   table D_001BC9D0. For every slot it draws the icon and its text: the
 *   selected slot gets a frame whose colour pulses between two values when the
 *   panel is in state 3, and an unlocked slot gets a plain blue frame. The
 *   text is white when the entry is marked in either bit mask and grey
 *   otherwise.
 * Evidence: D_001AAAB0 keeps the two colours and the blend amount of the
 *   pulse, func_121BB8 returns the bit mask of unlocked entries, and
 *   func_09CDF8 returns the layout rectangle for an identifier. Which menu
 *   page this is has not been proven.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x124090; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x124090 */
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

extern Slot D_001BC9D0[];
extern Entry D_0019F088[];
extern int *D_002E2A40;
extern int D_001BCF48;
extern Pulse D_001AAAB0;
extern char D_001B92B8[];
extern char D_001BCEA0[];
extern Unlocks D_001BC090;
extern void func_09AC30(short left, short top, short right, short bottom, float scaleX, float scaleY, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern char *func_10F330(int key);
extern void func_11DC90(char *object, char *ids, int mode, int *other);
extern void func_121B90(void *value);
extern void func_0A94B0(char *panel);
extern Panel *func_0A9458(char *panel);
extern int func_121BB8(Unlocks *unlocks);
extern int func_09CDF8(unsigned int id, Rect *rect, float initial);
extern void func_09DAF0(int id, int a, int b, int c, float scaleX, float scaleY, float angle, unsigned int color, float depth);
extern void func_097350(unsigned int color);
extern unsigned int func_196D18(float value);
extern void func_09BC40(int text, Rect *rect, unsigned int color);

static inline unsigned int LerpByte(unsigned int from, unsigned int to, float amount)
{
    return func_196D18(amount * (float)(int)(to - from) + (float)(int)from);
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
    func_09DAF0(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_124090(void)
{
    Rect rect;
    Panel *panel;
    int active;
    int unlocked;
    int i;
    int text;
    unsigned int color;

    active = 0;
    func_09AC30(0, 0, 0x1E0, 0x110, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11DC90(func_10F330(0x6F3), D_001B92B8, 1, 0);
    func_121B90(0);
    func_0A94B0(D_001BCEA0);
    panel = func_0A9458(D_001BCEA0);
    if (panel != 0)
        active = panel->state == 3;
    unlocked = func_121BB8(&D_001BC090);
    for (i = 0; D_001BC9D0[i].icon != 0; i++) {
        color = 0xFFFFFFFF;
        text = D_0019F088[D_002E2A40[i]].item->text;
        func_09CDF8(D_001BC9D0[i].region, &rect, 0.0f);
        DrawIcon(D_001BC9D0[i].icon, 0, 0xFFFFFFFF);
        if (active && i == D_001BCF48) {
            func_097350(LerpColor(IsClear(unlocked, i) ? D_001AAAB0.from : 0xFFFF0000, D_001AAAB0.to, D_001AAAB0.amount));
            DrawIcon(D_001BC9D0[i].frame, 4, 0xFFFFFFFF);
        } else if (IsSet(unlocked, i)) {
            func_097350(0xFFFF0000);
            DrawIcon(D_001BC9D0[i].frame, 4, 0xFFFFFFFF);
        }
        if (IsClear(D_001BC090.seen | unlocked, i))
            color = 0x80A0A0A0;
        func_09BC40(text, &rect, color);
    }
}
