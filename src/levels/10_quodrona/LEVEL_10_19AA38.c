/* RAC5 role
 * Symbol: func_19AA38
 * Name: StartRandomWeightedEntry
 * Kind: descriptive
 * Subsystem: Gameplay / Random selection
 * Confidence: high
 * Behavior: Selects one of two weighted tables, D_0022DCD0 when the linked
 *   record's word at 0x1C is 5 and D_0022DCB8 otherwise. It sums the weights
 *   up to the first negative one, draws a random value in that total, walks
 *   the table until the value falls within an entry's weight and passes that
 *   entry's byte id with the object to func_199540. It returns nothing.
 * Evidence: The random value is rand() scaled by 1/2147483648, and both
 *   loops stop at a negative weight. What func_199540 starts for an id, and
 *   what kind 5 stands for, are not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19AA38; one complete USA placement
 */

/* LEVEL_10.REL:0x19AA38 */
typedef struct Item {
    unsigned char id;
    char pad_01[3];
    float weight;
} Item;

typedef struct Ext {
    unsigned char first;
    char pad_01[0x1B];
    int kind;
} Ext;

typedef struct Obj {
    char pad_00[0x58];
    Ext *ext;
} Obj;

extern Item D_0022DCB8[];
extern Item D_0022DCD0[];

extern int rand(void);
extern void func_199540(Obj *o, int id);

void func_19AA38(Obj *o)
{
    Item *t;
    Item *p;
    float *w;
    float total;
    float target;
    int i;

    if (o->ext->kind == 5) {
        t = D_0022DCD0;
    } else {
        t = D_0022DCB8;
    }
    total = 0.0f;
    if (0.0f <= t->weight) {
        i = 0;
        do {
            total += t[i].weight;
            i++;
        } while (0.0f <= t[i].weight);
    }
    target = total * ((float)rand() * 4.656612873077393e-10f);
    if (0.0f <= t->weight) {
        i = 0;
        w = &t->weight;
        do {
            p = &t[i];
            if (target <= *w) {
                func_199540(o, p->id);
                return;
            }
            target -= *w;
            i++;
            w += 2;
        } while (0.0f <= *w);
    }
}
