/* RAC5 role
 * Symbol: func_0EF3D0
 * Name: DrawMultiplayerStatusPanel
 * Kind: inferred
 * Subsystem: HUD / Multiplayer
 * Confidence: medium
 * Behavior: Draws the status panel of a multiplayer game for one player
 *   slot, but only in the screen states 0x10 to 0x13 and not while func_0E5970
 *   reports a value. It picks a frame element, then draws one or two colored
 *   bars widened by two pixels, and goes through a table of icon entries for
 *   the current mode. Entries of kind 5 are shown bright or dimmed per slot
 *   and position from a byte table; the others follow their style: full,
 *   scaled opacity, dimmed, or tinted with a color looked up by index.
 * Evidence: D_00131510 is compared with 0x10 to 0x13, D_002049C8 selects the
 *   row of every layout table and D_0011AC3C supplies the opacity. func_0881E8
 *   shows a layout element, func_085298 fills a rectangle and func_0862C0
 *   draws an icon with a size and color. Which mode or team the zero test of
 *   func_0E59A8 stands for is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0EF3D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0EF3D0 */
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

extern int D_00131510;
extern int D_0011AC3C;
extern int D_0011B8CC;
extern int D_002049C8;
extern const int D_00130EA0[][2];
extern const int D_00130EC8[][2];
extern const int D_00130EF0[][2];
extern const int D_00130F18[][2];
extern const int D_00130F40[][2];
extern const int D_00130F68[][2];
extern const unsigned int D_00130F90[];
extern const unsigned int D_00130FA8[];
extern const float D_00130FC0[];
extern const float D_00130FE0[];
extern unsigned char D_0011B8C0[];
extern Entry D_0011AC40[][8];
extern Entry D_0011B280[][8];

extern int func_0E5970(void);
extern int func_0E59A8(void);
extern int func_0E59B8(void);
extern unsigned int func_0E7CA8(int index);
extern int func_0F9448(float value);
extern void func_0881E8(int id, int a, int b, int c, float sx, float sy, float angle, unsigned int color, float delay);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern void func_0862C0(int icon, short x, short y, unsigned short width, unsigned short height, unsigned int color);

static __inline__ void Show(int id, unsigned int color)
{
    func_0881E8(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

static __inline__ int IsFinal(int team)
{
    return team && D_00131510 == 0x13;
}

static __inline__ Entry *GetEntry(int team, unsigned int i)
{
    return team ? &D_0011B280[D_002049C8][i] : &D_0011AC40[D_002049C8][i];
}

static __inline__ unsigned int BarCount(int single)
{
    return single ? 1 : 2;
}

static __inline__ void DrawIcon(int icon, int x, int y, short width, short height, unsigned int color)
{
    func_0862C0(icon, x, y, width, height, color);
}

static __inline__ void DrawEntries(int slot, int team, int offset)
{
    unsigned int count;
    unsigned int k;
    int player;

    player = 0;
    count = team ? D_00130FA8[D_002049C8] : D_00130F90[D_002049C8];
    for (k = 0; k < count; k++) {
        Entry *entry = GetEntry(team, k);
        short width = D_00130FC0[entry->kind] * 16.0f;
        short height = D_00130FE0[entry->kind] * 16.0f;
        int x = entry->x + offset;
        int icon = entry->icon;

        if (entry->kind == 5) {
            unsigned char *shown = &D_0011B8C0[slot * func_0E59B8() * 3 + player];

            if (*shown) {
                DrawIcon(icon, x, entry->y, width, height, (D_0011AC3C << 24) | 0xFFFFFF);
            } else {
                DrawIcon(icon, x, entry->y, width, height, ((int)((float)D_0011AC3C * 0.4000000059604645f) << 24) | 0x888888);
            }
            player++;
            if (player == 3)
                player = 0;
        } else {
            switch (entry->style) {
            case 1:
                DrawIcon(icon, x, entry->y, width, height, (D_0011AC3C << 24) | 0xFFFFFF);
                break;
            case 2:
                DrawIcon(icon, x, entry->y, width, height, ((int)(entry->alpha * (float)D_0011AC3C) << 24) | 0xFFFFFF);
                break;
            case 3:
                DrawIcon(icon, x, entry->y, width, height, ((int)((float)D_0011AC3C * 0.4000000059604645f) << 24) | 0x888888);
                break;
            case 4: {
                int index = func_0F9448(entry->index * 0.0010000000474974513f);
                unsigned int color = index == 2 ? 0x66888888 : func_0E7CA8(index);

                func_0862C0(icon, x, entry->y, width, height, (color & 0xFFFFFF) | ((int)(entry->alpha * (float)D_0011AC3C) << 24));
                break;
            }
            }
        }
    }
}

void func_0EF3D0(int slot)
{
    int team;
    int single;
    int offset;
    unsigned int bars;
    unsigned int i;

    if (D_00131510 != 0x10 && D_00131510 != 0x11 && D_00131510 != 0x13 && D_00131510 != 0x12)
        return;
    if (func_0E5970())
        return;
    team = func_0E59A8();
    if (D_00131510 == 0x10 && !func_0E5970()) {
        Show(team ? 0x55D : 0x55E, (D_0011AC3C << 24) | 0xFFFFFF);
        single = team;
    } else {
        single = IsFinal(team);
        Show(single ? 0x55B : 0x55C, (D_0011AC3C << 24) | 0xFFFFFF);
    }
    offset = single ? D_0011B8CC : 0;
    bars = BarCount(single);
    for (i = 0; i < bars; i++) {
        Rect r;
        int color;

        r.x = D_00130EA0[D_002049C8][i] + offset;
        r.right = D_00130EC8[D_002049C8][i] + offset;
        r.y = D_00130EF0[D_002049C8][i];
        r.bottom = D_00130F18[D_002049C8][i];
        color = team ? D_00130F68[D_002049C8][i] : D_00130F40[D_002049C8][i];
        func_085298(r.x - 2, r.y - 2, r.right + 2, r.bottom + 2, (color & 0xFFFFFF) | (D_0011AC3C << 24));
    }
    DrawEntries(slot, team, offset);
}
