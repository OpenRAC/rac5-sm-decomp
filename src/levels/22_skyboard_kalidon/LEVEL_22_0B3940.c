/* RAC5 role
 * Symbol: func_0B3940
 * Name: DrawOwnedMapIcons
 * Kind: descriptive
 * Subsystem: HUD / Map icons
 * Confidence: medium
 * Behavior: Walks every group in a table and every entry in the group's
 *   list, and draws the entries whose owner matches the current one. Each
 *   entry's position is converted to screen coordinates and its icon is drawn
 *   twice: first in black one pixel right and down, then in the current
 *   colour. Kinds 1 to 4 and kind 7 are drawn at half size, and kind 0x2D
 *   always uses a fixed colour. One entry in group 0x3AF is turned by 45
 *   degrees.
 * Evidence: The scale is D_0015FEF8, the group count D_0015FEA0 and the
 *   special entry D_0014F830. That the current owner is a player or team comes
 *   only from the comparison with func_095020, so it is inferred. The first
 *   value of the scale is not read; the game forms the upper half of its
 *   address at the start of the function.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B3940; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B3940 */
typedef struct {
    unsigned short x, y;
    unsigned int kind;
    int pad8;
    int owner;
} Ent;
typedef struct {
    char pad0[4];
    int id;
    char pad8[0x24];
    Ent **list;
} Obj;
extern Obj *D_002811B0[];
extern unsigned int D_0015FEA0;
extern float D_0015FEF8;
extern Ent D_0014F830;
extern int func_095020(void);
extern int func_0A1138(void *p);
extern void func_0B35D0(short *a, short *b, float x, float y);
extern void func_09B8F0(int id, short x, short y, float sx, float sy, int c0, int c1, int c2, int c3, float rot);
extern char D_0015FEA8[];

static __inline__ float IconScale(float factor)
{
    return D_0015FEF8 * factor;
}

static __inline__ float ScaleForKind(unsigned int kind)
{
    if (kind == 0)
        return IconScale(1.0f);
    if (kind < 5 || kind == 7)
        return IconScale(0.5f);
    return IconScale(1.0f);
}

void func_0B3940(void)
{
    unsigned int i;
    unsigned int j;
    int owner;
    int col;
    short pos[2];
    Ent *e;
    float rot;
    /* The first value is not read: every entry sets its own. The game forms the upper half of the address of D_0015FEF8 for it
       at the start of the function. */
    float sc = D_0015FEF8; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms at the start; without it the code is 8 bytes longer */
    int c;

    owner = func_095020();
    col = func_0A1138(D_0015FEA8);
    for (i = 0; i < D_0015FEA0; i++) {
        for (j = 0; D_002811B0[i]->list != 0 && D_002811B0[i]->list[j] != 0; j++) {
            e = D_002811B0[i]->list[j];
            rot = 0.0f;
            if (D_002811B0[i]->id == 0x3AF && e == &D_0014F830)
                rot = 0.7853981852531433f;
            sc = ScaleForKind(e->kind);
            if (e->owner == owner) {
                pos[0] = 0;
                pos[1] = 0;
                func_0B35D0(&pos[0], &pos[1], (float)e->x, (float)e->y);
                func_09B8F0(e->kind, pos[0] + 1, pos[1] + 1, sc, sc, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, rot);
                c = col;
                if (e->kind == 0x2D)
                    c = 0xE080FFFF;
                func_09B8F0(e->kind, pos[0], pos[1], sc, sc, c, c, c, c, rot);
            }
        }
    }
}
