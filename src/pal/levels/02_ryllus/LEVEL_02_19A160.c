/* RAC5 role
 * Symbol: func_19A160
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
 *   activate callback of LaserTracer. func_199F08 fills the settings table,
 *   func_024198 rewrites the flag bits of an item record for a gadget, here
 *   number 11, func_19A878 draws the beam and the trail, func_06FE50 copies
 *   the view settings and func_19A0B8 resets the scope.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x19B518
 */

/* LEVEL_02.REL:0x19B518 */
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

extern Game *D_002095A4[1];
extern Sample D_00239CC8;
extern Sample D_00239CA8;
extern char D_0021D408[];
extern void func_06FE50(struct Block *blk, Sample *first, Sample *second, int mode, float fx, float fy, float fz);
extern void func_193520(char *item);
extern void func_1944F0(char *a0);
extern void func_199F08(void);
extern void func_19A0B8(char *a0);
extern void func_19A878(void *object);
extern void func_1FDBA0(struct A1E8F08 *p, struct B1E8F08 *b, int c);
extern void func_1FDC50(char *a0, char *a1);
extern void func_024198(char *part, int a1, int a2, int a3);

int func_19A160(Obj *o)
{
    Rec *rec;
    Game *g;

    func_199F08();
    rec = o->rec;
    rec->b0D = 0;
    rec->game = D_002095A4[0];
    rec->f08 = (2.0f / STEP);
    g = D_002095A4[0];
    func_024198(o->part, 0xB, g->fF8, -1);
    o->hold->handler = func_19A878;
    func_06FE50((struct Block *)g, &D_00239CC8, &D_00239CA8, 1, 0.6f, 0.4f, 20.0f);
    func_1FDBA0((struct A1E8F08 *)((char *)rec + 0x230), (struct B1E8F08 *)D_0021D408, (int)((char *)rec + 0x198));
    func_1FDC50((char *)rec + 0x1C8, D_0021D408);
    func_1944F0((char *)rec + 0x44);
    func_193520((char *)o);
    func_19A0B8((char *)o);
    return 1;
}
