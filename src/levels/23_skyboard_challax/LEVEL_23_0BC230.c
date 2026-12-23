/* RAC5 role
 * Symbol: func_0BC230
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
 * Evidence: The scale is D_001D3F78, the group count D_001D3F20 and the
 *   special entry D_001C38B0. That the current owner is a player or team comes
 *   only from the comparison with func_09D780, so it is inferred. The first
 *   value of the scale is not read; the game forms the upper half of its
 *   address at the start of the function.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BC230; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BC230 */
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
extern Obj *D_002FCA30[];
extern unsigned int D_001D3F20;
extern float D_001D3F78;
extern Ent D_001C38B0;
extern int func_09D780(void);
extern int func_0A9898(void *p);
extern void func_0BBEC0(short *a, short *b, float x, float y);
extern void func_0A4050(int id, short x, short y, float sx, float sy, int c0, int c1, int c2, int c3, float rot);
extern char D_001D3F28[];

static __inline__ float IconScale(float factor)
{
    return D_001D3F78 * factor;
}

static __inline__ float ScaleForKind(unsigned int kind)
{
    if (kind == 0)
        return IconScale(1.0f);
    if (kind < 5 || kind == 7)
        return IconScale(0.5f);
    return IconScale(1.0f);
}

void func_0BC230(void)
{
    unsigned int i;
    unsigned int j;
    int owner;
    int col;
    short pos[2];
    Ent *e;
    float rot;
    /* The first value is not read: every entry sets its own. The game forms the upper half of the address of D_001D3F78 for it
       at the start of the function. */
    float sc = D_001D3F78; /* FAKEMATCH: the first value is never read; it only accounts for half of its address, which retail forms at the start; without it the code is 8 bytes longer */
    int c;

    owner = func_09D780();
    col = func_0A9898(D_001D3F28);
    for (i = 0; i < D_001D3F20; i++) {
        for (j = 0; D_002FCA30[i]->list != 0 && D_002FCA30[i]->list[j] != 0; j++) {
            e = D_002FCA30[i]->list[j];
            rot = 0.0f;
            if (D_002FCA30[i]->id == 0x3AF && e == &D_001C38B0)
                rot = 0.7853981852531433f;
            sc = ScaleForKind(e->kind);
            if (e->owner == owner) {
                pos[0] = 0;
                pos[1] = 0;
                func_0BBEC0(&pos[0], &pos[1], (float)e->x, (float)e->y);
                func_0A4050(e->kind, pos[0] + 1, pos[1] + 1, sc, sc, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, rot);
                c = col;
                if (e->kind == 0x2D)
                    c = 0xE080FFFF;
                func_0A4050(e->kind, pos[0], pos[1], sc, sc, c, c, c, c, rot);
            }
        }
    }
}
