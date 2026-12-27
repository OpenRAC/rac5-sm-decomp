/* RAC5 role
 * Symbol: func_1848E0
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
 *   activate callback of LaserTracer. func_184688 fills the settings table,
 *   func_0235A0 rewrites the flag bits of an item record for a gadget, here
 *   number 11, func_184FF8 draws the beam and the trail, func_069740 copies
 *   the view settings and func_184838 resets the scope.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x185C88
 */

/* LEVEL_03.REL:0x185C88 */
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

extern Game *D_0020CC64[1];
extern Sample D_0023BF48;
extern Sample D_0023BF28;
extern char D_00220D10[];
extern void func_069740(struct Block *blk, Sample *first, Sample *second, int mode, float fx, float fy, float fz);
extern void func_17DCA0(char *item);
extern void func_17EC70(char *a0);
extern void func_184688(void);
extern void func_184838(char *a0);
extern void func_184FF8(void *object);
extern void func_201598(struct A1E8F08 *p, struct B1E8F08 *b, int c);
extern void func_201648(char *a0, char *a1);
extern void func_0235A0(char *part, int a1, int a2, int a3);

int func_1848E0(Obj *o)
{
    Rec *rec;
    Game *g;

    func_184688();
    rec = o->rec;
    rec->b0D = 0;
    rec->game = D_0020CC64[0];
    rec->f08 = (2.0f / STEP);
    g = D_0020CC64[0];
    func_0235A0(o->part, 0xB, g->fF8, -1);
    o->hold->handler = func_184FF8;
    func_069740((struct Block *)g, &D_0023BF48, &D_0023BF28, 1, 0.6f, 0.4f, 20.0f);
    func_201598((struct A1E8F08 *)((char *)rec + 0x230), (struct B1E8F08 *)D_00220D10, (int)((char *)rec + 0x198));
    func_201648((char *)rec + 0x1C8, D_00220D10);
    func_17EC70((char *)rec + 0x44);
    func_17DCA0((char *)o);
    func_184838((char *)o);
    return 1;
}
