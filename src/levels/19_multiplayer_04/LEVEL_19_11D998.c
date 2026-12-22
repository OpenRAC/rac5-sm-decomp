/* RAC5 role
 * Symbol: func_11D998
 * Name: DrawMultiplayerStatusPanel
 * Kind: inferred
 * Subsystem: HUD / Multiplayer
 * Confidence: medium
 * Behavior: Draws the status panel of a multiplayer game for one player
 *   slot, but only in the screen states 0x10 to 0x13 and not while func_1135A8
 *   reports a value. It picks a frame element, then draws one or two colored
 *   bars widened by two pixels, and goes through a table of icon entries for
 *   the current mode. Entries of kind 5 are shown bright or dimmed per slot
 *   and position from a byte table; the others follow their style: full,
 *   scaled opacity, dimmed, or tinted with a color looked up by index.
 * Evidence: D_001D16A0 is compared with 0x10 to 0x13, D_002E15F0 selects the
 *   row of every layout table and D_001B9714 supplies the opacity. func_09D380
 *   shows a layout element, func_09A430 fills a rectangle and func_09B458
 *   draws an icon with a size and color. Which mode or team the zero test of
 *   func_1135E0 stands for is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x11D998; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x11D998 */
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

extern int D_001D16A0;
extern int D_001B9714;
extern int D_001BA3A4;
extern int D_002E15F0;
extern const int D_001D1030[][2];
extern const int D_001D1058[][2];
extern const int D_001D1080[][2];
extern const int D_001D10A8[][2];
extern const int D_001D10D0[][2];
extern const int D_001D10F8[][2];
extern const unsigned int D_001D1120[];
extern const unsigned int D_001D1138[];
extern const float D_001D1150[];
extern const float D_001D1170[];
extern unsigned char D_001BA398[];
extern Entry D_001B9718[][8];
extern Entry D_001B9D58[][8];

extern int func_1135A8(void);
extern int func_1135E0(void);
extern int func_1135F0(void);
extern unsigned int func_115AB0(int index);
extern int func_197EE0(float value);
extern void func_09D380(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float delay);
extern void func_09A430(short x, short y, short right, short bottom, unsigned int color);
extern void func_09B458(int icon, short x, short y, unsigned short width, unsigned short height, unsigned int color);

static __inline__ void Show(int id, unsigned int color)
{
    func_09D380(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

static __inline__ int IsFinal(int team)
{
    return team && D_001D16A0 == 0x13;
}

static __inline__ Entry *GetEntry(int team, unsigned int i)
{
    return team ? &D_001B9D58[D_002E15F0][i] : &D_001B9718[D_002E15F0][i];
}

static __inline__ unsigned int BarCount(int single)
{
    return single ? 1 : 2;
}

static __inline__ void DrawIcon(int icon, int x, int y, short width, short height, unsigned int color)
{
    func_09B458(icon, x, y, width, height, color);
}

static __inline__ void DrawEntries(int slot, int team, int offset)
{
    unsigned int count;
    unsigned int k;
    int player;

    player = 0;
    count = team ? D_001D1138[D_002E15F0] : D_001D1120[D_002E15F0];
    for (k = 0; k < count; k++) {
        Entry *entry = GetEntry(team, k);
        short width = D_001D1150[entry->kind] * 16.0f;
        short height = D_001D1170[entry->kind] * 16.0f;
        int x = entry->x + offset;
        int icon = entry->icon;

        if (entry->kind == 5) {
            unsigned char *shown = &D_001BA398[slot * func_1135F0() * 3 + player];

            if (*shown) {
                DrawIcon(icon, x, entry->y, width, height, (D_001B9714 << 24) | 0xFFFFFF);
            } else {
                DrawIcon(icon, x, entry->y, width, height, ((int)((float)D_001B9714 * 0.4000000059604645f) << 24) | 0x888888);
            }
            player++;
            if (player == 3)
                player = 0;
        } else {
            switch (entry->style) {
            case 1:
                DrawIcon(icon, x, entry->y, width, height, (D_001B9714 << 24) | 0xFFFFFF);
                break;
            case 2:
                DrawIcon(icon, x, entry->y, width, height, ((int)(entry->alpha * (float)D_001B9714) << 24) | 0xFFFFFF);
                break;
            case 3:
                DrawIcon(icon, x, entry->y, width, height, ((int)((float)D_001B9714 * 0.4000000059604645f) << 24) | 0x888888);
                break;
            case 4: {
                int index = func_197EE0(entry->index * 0.0010000000474974513f);
                unsigned int color = index == 2 ? 0x66888888 : func_115AB0(index);

                func_09B458(icon, x, entry->y, width, height, (color & 0xFFFFFF) | ((int)(entry->alpha * (float)D_001B9714) << 24));
                break;
            }
            }
        }
    }
}

void func_11D998(int slot)
{
    int team;
    int single;
    int offset;
    unsigned int bars;
    unsigned int i;

    if (D_001D16A0 != 0x10 && D_001D16A0 != 0x11 && D_001D16A0 != 0x13 && D_001D16A0 != 0x12)
        return;
    if (func_1135A8())
        return;
    team = func_1135E0();
    if (D_001D16A0 == 0x10 && !func_1135A8()) {
        Show(team ? 0x55D : 0x55E, (D_001B9714 << 24) | 0xFFFFFF);
        single = team;
    } else {
        single = IsFinal(team);
        Show(single ? 0x55B : 0x55C, (D_001B9714 << 24) | 0xFFFFFF);
    }
    offset = single ? D_001BA3A4 : 0;
    bars = BarCount(single);
    for (i = 0; i < bars; i++) {
        Rect r;
        int color;

        r.x = D_001D1030[D_002E15F0][i] + offset;
        r.right = D_001D1058[D_002E15F0][i] + offset;
        r.y = D_001D1080[D_002E15F0][i];
        r.bottom = D_001D10A8[D_002E15F0][i];
        color = team ? D_001D10F8[D_002E15F0][i] : D_001D10D0[D_002E15F0][i];
        func_09A430(r.x - 2, r.y - 2, r.right + 2, r.bottom + 2, (color & 0xFFFFFF) | (D_001B9714 << 24));
    }
    DrawEntries(slot, team, offset);
}
