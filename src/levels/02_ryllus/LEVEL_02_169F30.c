/* RAC5 role
 * Symbol: func_169F30
 * Name: RefreshActorTarget
 * Kind: inferred
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Drops the cached target of an actor and finds a new one. When
 *   the actor's current node record is active, the target is the group member
 *   keyed by that node, and the actor's mover is updated from the node
 *   position. Otherwise it searches the space within 16 units of the actor and
 *   accepts the first hit when there was no earlier target or when the hit
 *   falls in the actor's own group index. In every case the actor's action is
 *   refreshed with func_1698B8 from the value chosen by func_16B2F0, and the
 *   actor's slot is released or claimed with func_16BF78 or func_16BD98.
 * Evidence: func_167BF0 returns the member whose key matches the node index,
 *   func_1D9670 copies the node position, and func_16B8F0 returns a table
 *   index for a second object. The meaning of the slot table and of flag bit 2
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x169F30; one complete USA placement
 */

/* LEVEL_02.REL:0x169F30 */
typedef struct { float x, y, z; } Vec3;
typedef struct { char pad00[0x30]; Vec3 pos; } Target;
typedef struct { char pad00[0xC]; unsigned char on; char pad0D[3]; } Node;
typedef struct { char pad00[0x54]; Node *nodes; } NodeTable;
typedef struct { char pad00[0x54]; char **members; } GroupTable;
typedef struct {
    char pad00[0x10];
    void *slots;
    GroupTable *groups;
    NodeTable *nodes;
    Target *target;
    unsigned char mover[0x58 - 0x20];
    unsigned char slot;
    unsigned char flags;
    unsigned char node;
    unsigned char group;
} State;
typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x45 - 0x3C];
    unsigned char key;
    char pad46[0x54 - 0x46];
    State *state;
} Actor;
typedef struct {
    char pad00[0x10];
    Target *object;
    char pad14[0x90 - 0x14];
} Hit;
extern int func_167BF0(char *object, unsigned char key);
extern void func_01AB40(void *p);
extern void func_1D9670(char *object, unsigned int index, float *out);
extern unsigned char func_033F80(unsigned char *o, float *v, int a2, int a3);
extern int func_16B2F0(Actor *o);
extern void func_1698B8(Actor *o, int key, int value);
extern void func_16BF78(void *o, unsigned char idx);
extern int func_01CF88(int out, int max, char *pos, int a3, int a4, int a5, int a6, float radius);
extern unsigned int func_16B8F0(char *o, char *other);
extern void func_16BD98(void *o, unsigned char i, int j);

static __inline__ void RefreshAction(Actor *o)
{
    int value = func_16B2F0(o);

    func_1698B8(o, o->key, value);
}

static __inline__ Node *GetNode(NodeTable *table, unsigned char index)
{
    Node *node = table->nodes;

    node += index;
    return node;
}

static __inline__ char *GetMember(GroupTable *table, unsigned char index)
{
    char **member = table->members;

    member += index;
    return *member;
}

void func_169F30(Actor *o)
{
    State *st;
    Hit hit;
    Target *found;
    int had;
    int n;
    int none;

    st = o->state;
    had = 0;
    if (st->target) {
        st->target = 0;
        had = 1;
    }
    if (GetNode(st->nodes, st->node)->on) {
        st->target = (Target *)func_167BF0(GetMember(st->groups, st->group), st->node);
        func_01AB40(&st->target->pos);
        func_1D9670((char *)st->nodes, st->node, (float *)&hit);
        func_033F80(st->mover, (float *)&hit, (int)&o->pos, 0);
        RefreshAction(o);
        func_16BF78(st->slots, st->slot);
        st->flags &= ~2;
    } else {
        n = func_01CF88((int)&hit.object, 16, (char *)&o->pos, 0x809, 0x801, 2, 0, 16.0f);
        found = hit.object;
        none = n < 1;
        if (none)
            found = 0;
        if (found && (!had || func_16B8F0((char *)o, (char *)&found->pos) == st->group)) {
            st->flags |= 2;
            st->target = found;
            func_01AB40(&found->pos);
            RefreshAction(o);
            func_16BD98(st->slots, st->slot, 1);
        } else {
            RefreshAction(o);
        }
    }
}
