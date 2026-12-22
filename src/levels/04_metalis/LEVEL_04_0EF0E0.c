/* RAC5 role
 * Symbol: func_0EF0E0
 * Name: SpawnConeParticles
 * Kind: descriptive
 * Subsystem: Particles / Creation
 * Confidence: medium
 * Behavior: Creates the configured number of particles at the position of a
 *   source and, when an output array is given, stores them there. Each
 *   particle gets the update callback func_0EF1F8 unless the last argument is
 *   set, its settings, source and kind, and is initialized with func_0EF338.
 *   Returns the number created; it stops when no particle is left.
 * Evidence: func_096CC0 returns a cleared particle record for a layer, a
 *   blend mode and a texture number. func_0EF338 chooses the color and a start
 *   point inside a cone from the settings.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0EF0E0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0EF0E0 */
typedef struct {
    float x, y, z;
} V3_t;

typedef struct {
    char pad0[0x34];
    unsigned int count;
} Def_t;

typedef struct {
    char pad0[0x30];
    V3_t pos;
} Src_t;

typedef struct {
    char pad0[0xC];
    Def_t *def;
    Src_t *src;
    char pad1[0x25 - 0x14];
    unsigned char kind;
} Sub_t;

typedef struct {
    void (*cb)(void *);
    char pad0[0xC - 4];
    V3_t pos;
    char pad1[0x30 - 0x18];
    Sub_t sub;
} Spawn_t;

typedef struct {
    char pad0[0x80];
    unsigned short id;
} Tbl_t;

extern Tbl_t D_002B25C0;
extern Spawn_t *func_096CC0(int a, int b, int c, int d, int e);
extern void func_0EF338(Spawn_t *s);
extern void func_0EF1F8(void *);

int func_0EF0E0(Spawn_t **out, Def_t *def, Src_t *src, int kind, int flag)
{
    unsigned int n;
    Spawn_t *s;
    Spawn_t **p;
    V3_t *sp;
    V3_t *dp;
    Sub_t *q;

    n = 0;
    p = out;
    sp = &src->pos;
    while (n < def->count) {
        s = func_096CC0(2, 3, D_002B25C0.id, 1, 1);
        if (s == 0)
            break;
        if (flag)
            s->cb = 0;
        else
            s->cb = func_0EF1F8;
        dp = &s->pos;
        q = &s->sub;
        dp->x = src->pos.x;
        dp->y = sp->y;
        dp->z = sp->z;
        q->def = def;
        q->src = src;
        q->kind = kind;
        func_0EF338(s);
        if (out != 0)
            *p = s;
        p++;
        n++;
    }
    return n;
}
