/* RAC5 role
 * Symbol: func_16F3F0
 * Name: SpawnEffectStack
 * Kind: inferred
 * Subsystem: Actors / Spawning
 * Confidence: medium
 * Behavior: Copies the actor's 4x4 matrix and creates five objects from the
 *   definition with key 0x69657FF4, each 32 units higher than the previous
 *   one, setting flag 0x80000 on each and keeping them in the actor's state.
 *   It then clears a state byte, sets a value of 110, passes the matrix raised
 *   by 32 units to func_051010 with D_002843D0, gives the actor's second
 *   position component to func_202930 and func_1B5FF8, and marks the actor as
 *   ready.
 * Evidence: The lookup walks the definition table behind D_0024FC50 and
 *   func_0844E0 returns the created object; func_202930 and func_1B5FF8 store
 *   the height in two and three records of fixed tables. Which actor this is
 *   and what the objects look like is not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16F3F0; one complete USA placement
 */

/* LEVEL_08.REL:0x16F3F0 */
typedef struct Mtx {
    float f[16];
} Mtx;

typedef struct Entry {
    char pad[0x24];
    int key;
    char pad2[0x44 - 0x28];
} Entry;

typedef struct Table {
    char pad[0x34];
    Entry *arr;
    unsigned int count;
} Table;

typedef struct Fx {
    char pad[0x64];
    unsigned int flags;
} Fx;

typedef struct State {
    char pad[4];
    float t;
    Fx *slot[5];
    char pad2[0x20 - 0x1C];
    unsigned char on;
} State;

typedef struct Actor {
    Mtx m;
    char pad[5];
    unsigned char ready;
    char pad2[0x58 - 0x46];
    State *state;
} Actor;

extern Table *D_0024FC50;
extern char D_002843D0[];

extern Fx *func_0844E0(Entry *e, unsigned int id, Mtx *m, int n);
extern void func_051010(char *a, Mtx *m);
extern void func_202930(float f);
extern void func_1B5FF8(float f);

static __inline__ Entry *FindEntry(int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++)
        if (D_0024FC50->arr[i].key == key)
            return &D_0024FC50->arr[i];
    return 0;
}

static __inline__ Fx *Spawn(int key, unsigned int id, Mtx *m, int n)
{
    Entry *entry = FindEntry(key);

    if (!entry)
        return 0;
    return func_0844E0(entry, id, m, n);
}

void func_16F3F0(Actor *a)
{
    State *st = a->state;
    Mtx m = a->m;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        Fx *fx = Spawn(0x69657FF4, 0xF02C9F9A, &m, 1);

        st->slot[i] = fx;
        fx->flags |= 0x80000;
        m.f[14] += 32.0f;
    }
    st->on = 0;
    m.f[14] = a->m.f[14] + 32.0f;
    st->t = 110.0f;
    func_051010(D_002843D0, &m);
    func_202930(a->m.f[13]);
    func_1B5FF8(a->m.f[13]);
    a->ready = 1;
}
