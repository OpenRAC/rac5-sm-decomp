/* RAC5 role
 * Symbol: func_0E8900
 * Name: SpawnConeParticles
 * Kind: descriptive
 * Subsystem: Particles / Creation
 * Confidence: medium
 * Behavior: Creates the configured number of particles at the position of a
 *   source and, when an output array is given, stores them there. Each
 *   particle gets the update callback func_0E8A18 unless the last argument is
 *   set, its settings, source and kind, and is initialized with func_0E8B58.
 *   Returns the number created; it stops when no particle is left.
 * Evidence: func_0937F8 returns a cleared particle record for a layer, a
 *   blend mode and a texture number. func_0E8B58 chooses the color and a start
 *   point inside a cone from the settings.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0E8900; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0E8900 */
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

extern Tbl_t D_002B2C40;
extern Spawn_t *func_0937F8(int a, int b, int c, int d, int e);
extern void func_0E8B58(Spawn_t *s);
extern void func_0E8A18(void *);

int func_0E8900(Spawn_t **out, Def_t *def, Src_t *src, int kind, int flag)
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
        s = func_0937F8(2, 3, D_002B2C40.id, 1, 1);
        if (s == 0)
            break;
        if (flag)
            s->cb = 0;
        else
            s->cb = func_0E8A18;
        dp = &s->pos;
        q = &s->sub;
        dp->x = src->pos.x;
        dp->y = sp->y;
        dp->z = sp->z;
        q->def = def;
        q->src = src;
        q->kind = kind;
        func_0E8B58(s);
        if (out != 0)
            *p = s;
        p++;
        n++;
    }
    return n;
}
