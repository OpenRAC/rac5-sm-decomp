/* RAC5 role
 * Symbol: func_1773F8
 * Name: LaserTracer::activate
 * Kind: recovered
 * Subsystem: Weapons / Laser Tracer
 * Confidence: high
 * Behavior: Activates the Laser Tracer. It prepares the settings table,
 *   links the record to the player, refreshes the availability flags of the
 *   item part, installs the callback that draws the weapon and sends the view
 *   settings of the weapon to the player. Then it sets up the beam, the trail
 *   and the scope and returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of LaserTracer. func_1771A0 fills the settings table,
 *   func_021DD8 rewrites the flag bits of an item record for a gadget, here
 *   number 11, func_177B10 draws the beam and the trail, func_067B78 copies
 *   the view settings and func_177350 resets the scope.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x178790
 */

/* LEVEL_06.REL:0x178790 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float f[2];
    int n;
} Sample;

struct Block;
struct A1E8F08;
struct B1E8F08;

typedef struct {
    char pad000[0xF8];
    int fF8;
} Game;

typedef struct {
    char pad00[0xDC];
    void *handler;
} Hold;

typedef struct {
    Game *game;
    char pad04[4];
    float f08;
    char pad0C;
    unsigned char b0D;
} Rec;

typedef struct {
    char pad00[0x48];
    Hold *hold;
    char pad4C[0xC];
    Rec *rec;
    char pad5C[0x18];
    char part[0x20];
} Obj;

extern Game *D_001E34E4[1];
extern Sample D_002107B8;
extern Sample D_00210798;
extern char D_001F7250[];
extern void func_067B78(struct Block *blk, Sample *first, Sample *second, int mode, float fx, float fy, float fz);
extern void func_1707B8(char *item);
extern void func_171788(char *a0);
extern void func_1771A0(void);
extern void func_177350(char *a0);
extern void func_177B10(void *object);
extern void func_1D7E50(struct A1E8F08 *p, struct B1E8F08 *b, int c);
extern void func_1D7F00(char *a0, char *a1);
extern void func_021DD8(char *part, int a1, int a2, int a3);

int func_1773F8(Obj *o)
{
    Rec *rec;
    Game *g;

    func_1771A0();
    rec = o->rec;
    rec->b0D = 0;
    rec->game = D_001E34E4[0];
    rec->f08 = (2.0f / STEP);
    g = D_001E34E4[0];
    func_021DD8(o->part, 0xB, g->fF8, -1);
    o->hold->handler = func_177B10;
    func_067B78((struct Block *)g, &D_002107B8, &D_00210798, 1, 0.6f, 0.4f, 20.0f);
    func_1D7E50((struct A1E8F08 *)((char *)rec + 0x230), (struct B1E8F08 *)D_001F7250, (int)((char *)rec + 0x198));
    func_1D7F00((char *)rec + 0x1C8, D_001F7250);
    func_171788((char *)rec + 0x44);
    func_1707B8((char *)o);
    func_177350((char *)o);
    return 1;
}
