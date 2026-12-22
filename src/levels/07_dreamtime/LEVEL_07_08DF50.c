/* RAC5 role
 * Symbol: func_08DF50
 * Name: RefreshAnimationSelection
 * Kind: inferred
 * Subsystem: Animation / Selection
 * Confidence: medium
 * Behavior: Drops the set pointer when the set has no entry for the active
 *   index, copies the requested number to the current one, optionally remapped
 *   through a table. It then looks for the matching entry in the owner list
 *   and stores its position, counts the consecutive rows that follow the
 *   current one up to a lower key, and stores the active index.
 * Evidence: The active index is D_0020A58C and the remap is enabled by a
 *   field of D_00254934. The names of the table fields are inferred from how
 *   they are indexed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x08DF50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x08DF50 */
typedef unsigned char u8;

typedef struct {
    int pad0;
    u8 key;
    char pad5[0xB];
} Entry08BEF0;

typedef struct {
    char pad0[0xC];
    Entry08BEF0 *tab[8];
    char pad2C[3];
    u8 count[1];
} Owner08BEF0;

typedef struct {
    char pad0[0x44];
    u8 key;
    char pad45[0xB];
} Row08BEF0;

typedef struct {
    char pad0[4];
    int count;
    Row08BEF0 *rows;
    char padC[8];
    u8 *map;
} Group08BEF0;

typedef struct {
    Group08BEF0 **groups;
    Owner08BEF0 *owner;
} Set08BEF0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    char pad6[2];
    Set08BEF0 *set;
} Obj08BEF0;

typedef struct {
    char pad0[0x14];
    int f14;
} Cfg08BEF0;

extern int D_0020A58C;
extern Cfg08BEF0 *D_00254934;

static __inline__ u8 RowKey(Row08BEF0 *r, int n) { r += n; return r->key; }
static __inline__ u8 RowKey2(Group08BEF0 *g, int n) { return g->rows[n].key; }
void func_08DF50(Obj08BEF0 *p)
{
    int i;
    int n;

    if (p->set->owner->count[D_0020A58C] == 0)
        p->set = 0;
    p->f1 = p->f0;
    if (D_00254934->f14) {
        p->f1 = p->set->groups[D_0020A58C]->map[p->f1];
    }
    for (i = 0; i < p->set->owner->count[D_0020A58C]; i++) {
        if (p->set->owner->tab[D_0020A58C][i].key == p->f1) {
            p->f3 = i;
            break;
        }
    }
    p->f2 = 1;
    for (n = p->f1 + 1; n < p->set->groups[D_0020A58C]->count; n++) {
        if (RowKey(p->set->groups[D_0020A58C]->rows, n) < p->f1)
            break;
        p->f2++;
    }
    p->f5 = D_0020A58C;
}
