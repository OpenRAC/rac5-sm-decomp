/* RAC5 role
 * Symbol: func_1249F8
 * Name: DrawUnlockPage
 * Kind: descriptive
 * Subsystem: Menu / Icon page
 * Confidence: medium
 * Behavior: Draws a gradient background and a title, then walks the slot
 *   table D_001BDB48. For every slot it draws the icon and its text: the
 *   selected slot gets a frame whose colour pulses between two values when the
 *   panel is in state 3, and an unlocked slot gets a plain blue frame. The
 *   text is white when the entry is marked in either bit mask and grey
 *   otherwise.
 * Evidence: D_001ABC30 keeps the two colours and the blend amount of the
 *   pulse, func_122520 returns the bit mask of unlocked entries, and
 *   func_09C688 returns the layout rectangle for an identifier. Which menu
 *   page this is has not been proven.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1249F8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1249F8 */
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

extern Slot D_001BDB48[];
extern Entry D_001A0208[];
extern int *D_002E2BC0;
extern int D_001BE0C0;
extern Pulse D_001ABC30;
extern char D_001BA430[];
extern char D_001BE018[];
extern Unlocks D_001BD208;
extern void func_09A4C0(short left, short top, short right, short bottom, float scaleX, float scaleY, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float depth);
extern char *func_10F9D0(int key);
extern void func_11E5F8(char *object, char *ids, int mode, int *other);
extern void func_1224F8(void *value);
extern void func_0A8D88(char *panel);
extern Panel *func_0A8D30(char *panel);
extern int func_122520(Unlocks *unlocks);
extern int func_09C688(unsigned int id, Rect *rect, float initial);
extern void func_09D380(int id, int a, int b, int c, float scaleX, float scaleY, float angle, unsigned int color, float depth);
extern void func_096BE0(unsigned int color);
extern unsigned int func_197EE0(float value);
extern void func_09B4D0(int text, Rect *rect, unsigned int color);

static inline unsigned int LerpByte(unsigned int from, unsigned int to, float amount)
{
    return func_197EE0(amount * (float)(int)(to - from) + (float)(int)from);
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
    func_09D380(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_1249F8(void)
{
    Rect rect;
    Panel *panel;
    int active;
    int unlocked;
    int i;
    int text;
    unsigned int color;

    active = 0;
    func_09A4C0(0, 0, 0x1E0, 0x110, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E, 0.0f);
    func_11E5F8(func_10F9D0(0x6F3), D_001BA430, 1, 0);
    func_1224F8(0);
    func_0A8D88(D_001BE018);
    panel = func_0A8D30(D_001BE018);
    if (panel != 0)
        active = panel->state == 3;
    unlocked = func_122520(&D_001BD208);
    for (i = 0; D_001BDB48[i].icon != 0; i++) {
        color = 0xFFFFFFFF;
        text = D_001A0208[D_002E2BC0[i]].item->text;
        func_09C688(D_001BDB48[i].region, &rect, 0.0f);
        DrawIcon(D_001BDB48[i].icon, 0, 0xFFFFFFFF);
        if (active && i == D_001BE0C0) {
            func_096BE0(LerpColor(IsClear(unlocked, i) ? D_001ABC30.from : 0xFFFF0000, D_001ABC30.to, D_001ABC30.amount));
            DrawIcon(D_001BDB48[i].frame, 4, 0xFFFFFFFF);
        } else if (IsSet(unlocked, i)) {
            func_096BE0(0xFFFF0000);
            DrawIcon(D_001BDB48[i].frame, 4, 0xFFFFFFFF);
        }
        if (IsClear(D_001BD208.seen | unlocked, i))
            color = 0x80A0A0A0;
        func_09B4D0(text, &rect, color);
    }
}
