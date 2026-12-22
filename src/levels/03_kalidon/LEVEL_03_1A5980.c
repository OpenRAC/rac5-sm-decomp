/* RAC5 role
 * Symbol: func_1A5980
 * Name: CheckHitOnPlayer
 * Kind: inferred
 * Subsystem: Enemy / Contact attack
 * Confidence: medium
 * Behavior: Tests the point one step ahead of the object against the
 *   collision shapes of the current part of the player, or against its box
 *   when it has no shapes. On contact it applies a hit with a strength from a
 *   table indexed by level and by a game flag, notifies a linked record and
 *   requests state 9 of the object.
 * Evidence: func_01F118 and func_111788 are sphere tests against a list of
 *   shapes and against a box, both with a radius of 0.5 and the player matrix.
 *   func_039E80 forwards a hit with a point, a source and a value to the
 *   player object. That the table holds damage values is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A5980; one complete USA placement
 */

/* LEVEL_03.REL:0x1A5980 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct {
    char pad00[0x10];
    Shapes *shapes;
    void *box;
    char pad18[0x34 - 0x18];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Cfg;

typedef struct {
    float matrix[16];
    Cfg *cfg;
    unsigned char part;
} Player;

typedef struct {
    char pad00[0x10];
    Vec3 step;
    char pad1C[0x30 - 0x1C];
    Vec3 pos;
    char pad3C[0x54 - 0x3C];
    char **rec;
} Obj;

typedef struct {
    char pad00[0x20];
    float values[1][4][4];
} Table;

extern Player *D_0025055C;
extern int D_002336F0;
extern Table D_00232D00;

extern int func_01F118(float x, Vec3 *a, void *items, int n, float *v);
extern int func_111788(float scale, Vec3 *pos, void *box, float *m);
extern int func_028170(void);
extern void func_039E80(long long a, long long b, long long pos, long long c, long long o);
extern void func_1A20A0(char *record);
extern void func_1A4B98(Obj *o, int state);

static __inline__ void Add3(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ float Value(const Table *table, int entry, int column)
{
    return table->values[D_002336F0 - 1][entry][column];
}

void func_1A5980(Obj *o)
{
    Vec3 p;
    Part *part;
    Player *player;
    char **rec;
    Table *table;
    int idx;
    unsigned char hit;

    rec = o->rec;
    player = D_0025055C;
    Add3(&p, &o->pos, &o->step);
    part = &player->cfg->parts[player->part];
    if (part->shapes != 0) {
        hit = func_01F118(0.5f, &p, part->shapes->items, part->shapes->count, player->matrix);
    } else {
        hit = func_111788(0.5f, &p, part->box, player->matrix);
    }
    if (hit != 0) {
        table = &D_00232D00;
        idx = func_028170();
        ((void (*)(long long a, long long b, long long pos, long long c, long long o, float f))func_039E80)(2, 2, (int)&o->pos, 0, (int)o, Value(table, idx, 1));
        func_1A20A0(rec[4]);
        func_1A4B98(o, 9);
    }
}
