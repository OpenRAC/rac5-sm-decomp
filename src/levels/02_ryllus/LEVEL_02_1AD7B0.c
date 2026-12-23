/* RAC5 role
 * Symbol: func_1AD7B0
 * Name: HitObjectsAroundMadCow
 * Kind: descriptive
 * Subsystem: Weapons / Mutant mad cow
 * Confidence: medium
 * Behavior: Hits the objects around an exploding mutant mad cow. It collects
 *   up to 32 objects within the given radius and skips the ones that
 *   func_1A8FD0 does not list and most objects of one class. Each remaining
 *   object gets the reaction callback of its class with the values of the
 *   weapon settings; the strength is halved for mode 2. The result goes to
 *   func_016950 for weapon 13, and an object that reacted is also passed to
 *   func_1EF1F8.
 * Evidence: func_01CD48 collects the objects near a point within the radius
 *   that it gets as its float argument. LEVEL_01:0x197090 calls this function
 *   with the radius 2.0, and its own caller is the update of the class
 *   MutantMadCow. func_016A28 tests the class key of the player object of the
 *   multiplayer modules. What func_1EF1F8 creates for the object is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AD7B0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1AD7B0 */
typedef struct Item Item;
typedef int (*Handler)(float scale, Item *item, int a, int b, int c, int d, void *skip);

typedef struct Cls {
    char pad_00[0x20];
    Handler handler;
} Cls;

typedef struct Link {
    int first;
} Link;

struct Item {
    char pad_00[0x40];
    Cls *cls;
    char pad_44[0x14];
    Link *link;
};

typedef struct Own {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x1C];
    Link *link;
} Own;

typedef struct Row {
    int mode;
    float scale;
    int a;
    int b;
} Row;

typedef struct Gl {
    char pad_00[0x530];
    Row row;
} Gl;

extern Gl D_0022DCD8;

extern unsigned int func_01CD48(Item **buf, int cap, float *pos, int p6, int p7, int p8, int one, float radius);
extern float func_1A8FD0(Item *item);
extern int func_016A28(Item *item);
extern int func_0412D8(int first, int skip);
extern int func_016950(int a, int b, Item *item, int result);
extern void func_1EF1F8(Own *o, Item *item, int a, int b);

void func_1AD7B0(Own *o, float f)
{
    Item *buf[32];
    unsigned int n;
    unsigned int i;
    Item *it;
    Cls *cls;
    Row *r;
    Gl *g;
    float scale;
    float none;
    int result;

    n = func_01CD48(buf, 0x20, o->pos, 0x129, 0x101, 2, 1, f);
    for (i = 0; i < n; i++) {
        none = -1.0f;
        g = &D_0022DCD8;
        it = buf[i];
        if (func_1A8FD0(it) != none) {
            if (func_016A28(it) == 0 || func_0412D8(it->link->first, (int)o) != 0) {
                cls = it->cls;
                if (cls->handler == 0) {
                    result = -1;
                } else {
                    r = &g->row;
                    if (r->mode < 0) {
                        scale = r->scale;
                    } else if (r->mode < 2) {
                        scale = r->scale;
                    } else if (r->mode == 2) {
                        scale = r->scale * 0.5f;
                    } else {
                        scale = r->scale;
                    }
                    result = cls->handler(scale, it, r->a, r->b, 0, 0, o);
                }
                func_016950(*(int *)o->link, 0xD, it, result);
                if (result) {
                    func_1EF1F8(o, it, 1, 0);
                }
            }
        }
    }
}
