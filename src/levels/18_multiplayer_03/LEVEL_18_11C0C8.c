/* RAC5 role
 * Symbol: func_11C0C8
 * Name: DrawMultiplayerStatusPanel
 * Kind: inferred
 * Subsystem: HUD / Multiplayer
 * Confidence: medium
 * Behavior: Draws the status panel of a multiplayer game for one player
 *   slot, but only in the screen states 0x10 to 0x13 and not while func_111BB8
 *   reports a value. It picks a frame element, then draws one or two colored
 *   bars widened by two pixels, and goes through a table of icon entries for
 *   the current mode. Entries of kind 5 are shown bright or dimmed per slot
 *   and position from a byte table; the others follow their style: full,
 *   scaled opacity, dimmed, or tinted with a color looked up by index.
 * Evidence: D_001D1A20 is compared with 0x10 to 0x13, D_002E17F0 selects the
 *   row of every layout table and D_001B9A1C supplies the opacity. func_09CB00
 *   shows a layout element, func_099BB0 fills a rectangle and func_09ABD8
 *   draws an icon with a size and color. Which mode or team the zero test of
 *   func_111BF0 stands for is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11C0C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11C0C8 */
typedef struct {
    int x, y, right, bottom;
} Rect;

typedef struct {
    int pad00;
    int kind;
    int pad08;
    int icon;
    int style;
    float alpha;
    float index;
    int pad1C;
    short x;
    short y;
    int pad24;
} Entry;

extern int D_001D1A20;
extern int D_001B9A1C;
extern int D_001BA6AC;
extern int D_002E17F0;
extern const int D_001D13B0[][2];
extern const int D_001D13D8[][2];
extern const int D_001D1400[][2];
extern const int D_001D1428[][2];
extern const int D_001D1450[][2];
extern const int D_001D1478[][2];
extern const unsigned int D_001D14A0[];
extern const unsigned int D_001D14B8[];
extern const float D_001D14D0[];
extern const float D_001D14F0[];
extern unsigned char D_001BA6A0[];
extern Entry D_001B9A20[][8];
extern Entry D_001BA060[][8];

extern int func_111BB8(void);
extern int func_111BF0(void);
extern int func_111C00(void);
extern unsigned int func_1140C0(int index);
extern int func_1981B8(float value);
extern void func_09CB00(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float delay);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09ABD8(int icon, short x, short y, unsigned short width, unsigned short height, unsigned int color);

static __inline__ void Show(int id, unsigned int color)
{
    func_09CB00(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

static __inline__ int IsFinal(int team)
{
    return team && D_001D1A20 == 0x13;
}

static __inline__ Entry *GetEntry(int team, unsigned int i)
{
    return team ? &D_001BA060[D_002E17F0][i] : &D_001B9A20[D_002E17F0][i];
}

static __inline__ unsigned int BarCount(int single)
{
    return single ? 1 : 2;
}

static __inline__ void DrawIcon(int icon, int x, int y, short width, short height, unsigned int color)
{
    func_09ABD8(icon, x, y, width, height, color);
}

static __inline__ void DrawEntries(int slot, int team, int offset)
{
    unsigned int count;
    unsigned int k;
    int player;

    player = 0;
    count = team ? D_001D14B8[D_002E17F0] : D_001D14A0[D_002E17F0];
    for (k = 0; k < count; k++) {
        Entry *entry = GetEntry(team, k);
        short width = D_001D14D0[entry->kind] * 16.0f;
        short height = D_001D14F0[entry->kind] * 16.0f;
        int x = entry->x + offset;
        int icon = entry->icon;

        if (entry->kind == 5) {
            unsigned char *shown = &D_001BA6A0[slot * func_111C00() * 3 + player];

            if (*shown) {
                DrawIcon(icon, x, entry->y, width, height, (D_001B9A1C << 24) | 0xFFFFFF);
            } else {
                DrawIcon(icon, x, entry->y, width, height, ((int)((float)D_001B9A1C * 0.4000000059604645f) << 24) | 0x888888);
            }
            player++;
            if (player == 3)
                player = 0;
        } else {
            switch (entry->style) {
            case 1:
                DrawIcon(icon, x, entry->y, width, height, (D_001B9A1C << 24) | 0xFFFFFF);
                break;
            case 2:
                DrawIcon(icon, x, entry->y, width, height, ((int)(entry->alpha * (float)D_001B9A1C) << 24) | 0xFFFFFF);
                break;
            case 3:
                DrawIcon(icon, x, entry->y, width, height, ((int)((float)D_001B9A1C * 0.4000000059604645f) << 24) | 0x888888);
                break;
            case 4: {
                int index = func_1981B8(entry->index * 0.0010000000474974513f);
                unsigned int color = index == 2 ? 0x66888888 : func_1140C0(index);

                func_09ABD8(icon, x, entry->y, width, height, (color & 0xFFFFFF) | ((int)(entry->alpha * (float)D_001B9A1C) << 24));
                break;
            }
            }
        }
    }
}

void func_11C0C8(int slot)
{
    int team;
    int single;
    int offset;
    unsigned int bars;
    unsigned int i;

    if (D_001D1A20 != 0x10 && D_001D1A20 != 0x11 && D_001D1A20 != 0x13 && D_001D1A20 != 0x12)
        return;
    if (func_111BB8())
        return;
    team = func_111BF0();
    if (D_001D1A20 == 0x10 && !func_111BB8()) {
        Show(team ? 0x55D : 0x55E, (D_001B9A1C << 24) | 0xFFFFFF);
        single = team;
    } else {
        single = IsFinal(team);
        Show(single ? 0x55B : 0x55C, (D_001B9A1C << 24) | 0xFFFFFF);
    }
    offset = single ? D_001BA6AC : 0;
    bars = BarCount(single);
    for (i = 0; i < bars; i++) {
        Rect r;
        int color;

        r.x = D_001D13B0[D_002E17F0][i] + offset;
        r.right = D_001D13D8[D_002E17F0][i] + offset;
        r.y = D_001D1400[D_002E17F0][i];
        r.bottom = D_001D1428[D_002E17F0][i];
        color = team ? D_001D1478[D_002E17F0][i] : D_001D1450[D_002E17F0][i];
        func_099BB0(r.x - 2, r.y - 2, r.right + 2, r.bottom + 2, (color & 0xFFFFFF) | (D_001B9A1C << 24));
    }
    DrawEntries(slot, team, offset);
}
