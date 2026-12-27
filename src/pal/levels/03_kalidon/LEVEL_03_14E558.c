/* RAC5 role
 * Symbol: func_14E558
 * Name: ConsumeUseAndSetHitEffect
 * Kind: inferred
 * Subsystem: Level logic
 * Confidence: low
 * Behavior: For an owner whose link has the expected tag, takes one use away, sets the
 *   times of the hit effect and returns the owner to state 8.
 * Evidence: The body tests the tag 0xEF38865E, lowers the count of func_0244F8(3, id)
 *   and calls func_07CB08.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x14F880
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Link {
    char pad[0x24];
    unsigned int tag;
};

struct Ent {
    char pad0[0xF8];
    int id;
    char pad1[0x174];
    float heat;
};

struct Uses {
    char pad[0x40];
    int count;
};

struct Fx {
    struct Ent *ent;
    float a;
    int mode;
    float b;
};

struct Owner {
    char pad0[0x40];
    struct Link *link;
    char pad1[1];
    unsigned char state;
    char pad2[0x12];
    struct Fx *fx;
};

extern const int D_002336F0;
extern unsigned char D_0024BDB0[];
extern int func_0244F8(int a, int b);
extern void func_07CB08(struct Owner *o, int a, int b, int c, float d, float e);

void func_14E558(struct Owner *o)
{
    struct Fx *p;
    struct Ent *g;
    int r;

    if (o->link->tag != 0xEF38865E) {
        return;
    }
    p = o->fx;
    g = p->ent;
    r = func_0244F8(3, g->id);
    ((struct Uses *)r)->count -= 1;
    p->a = 1.5000298f;
    p->b = (6.000119209289551f / STEP);
    if (g->heat > 0.009999999776482582f) {
        p->b = 0.41667497f;
    }
    p->mode = 3;
    func_07CB08(o, 3, 0, 1, 0.10000000149011612f, 0.0f);
    o->state = 8;
    if (D_002336F0 == 7 && (unsigned int)(D_0024BDB0[0xD] - 1) < 0x3F) {
        D_0024BDB0[0xD] = 0x80;
    } else if (D_002336F0 == 9 && (unsigned int)(D_0024BDB0[0xD] - 1) < 0x3F) {
        D_0024BDB0[0xD] = 0x80;
    }
}
