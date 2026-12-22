/* RAC5 role
 * Symbol: func_15CBB0
 * Name: TurnAndCompactParticles
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Walks a list of emitters. In each particle array it rotates the
 *   2D heading of every owned particle by the sine and cosine in D_0035FED8
 *   and D_0035FEDC, and fills every slot without an owner with the last
 *   particle, correcting the moved particle's back pointer. It stores the new
 *   count and renormalises the heading at the index in D_001D8904, one per
 *   call, then advances that index and wraps it at the total count.
 * Evidence: The rotation, the 0x44-byte record copy and the reciprocal
 *   square root are all in the body; the back pointer is reached through the
 *   owner's record at +0x58. Which emitters are in the list is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x15CBB0; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x15CBB0 */
typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Part Part;

typedef struct Ext {
    char pad_00[8];
    Part *part;
} Ext;

typedef struct Owner {
    char pad_00[0x58];
    Ext *ext;
} Owner;

struct Part {
    char pad_00[0x34];
    Owner *owner;
    Vec2 dir;
    int w40;
};

typedef struct Emit {
    struct Emit *next;
    char pad_04[8];
    Part *parts;
    int count;
} Emit;

typedef struct List {
    char pad_00[8];
    Emit *head;
} List;

extern float sqrtf(float x);
extern float D_0035FED8;
extern float D_0035FEDC;
extern int D_001D8904;

static __inline__ void Normalize(Vec2 *v)
{
    float k = 1.0f / sqrtf(v->x * v->x + v->y * v->y);

    v->x = v->x * k;
    v->y = v->y * k;
}

void func_15CBB0(List *l)
{
    float s = D_0035FED8;
    float c = D_0035FEDC;
    int total = 0;
    int budget = D_001D8904;
    Emit *e;

    for (e = l->head; e != 0; e = e->next) {
        Part *p = e->parts;
        Part *end = p + e->count;
        int n;

        do {
            if (p->owner != 0) {
                float x = p->dir.x;
                float y = p->dir.y;

                p->dir.x = c * x - s * y;
                p->dir.y = c * y + s * x;
                p++;
            } else {
                end--;
                *p = *end;
                if (end->owner != 0) {
                    end->owner->ext->part = p;
                }
            }
        } while (p != end);
        n = end - e->parts;
        e->count = n;
        if (budget < n) {
            Normalize(&e->parts[budget].dir);
            budget += 0xFFFF;
        }
        total += n;
        budget -= n;
    }
    D_001D8904++;
    if (D_001D8904 >= total) {
        D_001D8904 = 0;
    }
}
