/* RAC5 role
 * Symbol: func_18CAE0
 * Name: Lvl05WaveIsle::activate
 * Kind: recovered
 * Subsystem: Medical outpost / Wave isle
 * Confidence: high
 * Behavior: Activates an isle of the wave fight. It turns the stored offsets
 *   of its record into addresses: the owner, six members and two listeners.
 *   Each member loses the lowest bit of a flag byte; each listener gets the
 *   flags 0x430 and its notify callback. The isle gets flag 0x10 and is
 *   entered as a child of the owner. Returns 1, or 0 when an offset is missing
 *   or its target has no model.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Lvl05WaveIsle. D_001F5E14 is the base of the stored
 *   offsets. func_1632D0 appends the object and func_18CD40 to the list of
 *   children, and func_18CD40 lights the six members up again.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18CAE0; one complete USA placement
 */

/* LEVEL_05.REL:0x18CAE0 */
typedef struct Target Target;

typedef struct {
    char pad00[0x28];
    void (*notify)(Target *t);
} VTbl;

typedef struct {
    char pad00[0x10];
    VTbl *vt;
} Type;

struct Target {
    char pad00[0x40];
    Type *type;
    char pad44[0x1D];
    unsigned char b61;
    char pad62[2];
    unsigned int flags;
};

typedef struct {
    Target *w[6];
    Target *list[2];
    Target *f20;
} Rec;

typedef struct {
    char pad00[0x54];
    Rec *rec;
    char pad58[0xC];
    unsigned int flags;
} Obj;

extern int D_001F5E14;
extern void func_18CD40(void *object);
extern void func_1632D0(char *object, char *member, int value);

int func_18CAE0(Obj *o)
{
    Rec *rec = o->rec;
    Target *t;
    Target *u;
    Target *t2;
    unsigned int i;
    unsigned int j;
    int v;
    int w;
    int x;
    int ok;
    int ok2;
    int ok3;

    v = (int)rec->f20;
    if (v == 0) {
        ok = 0;
    } else {
        t = (Target *)(D_001F5E14 + v);
        if (*(int *)((char *)t + 0x40) == 0) {
            rec->f20 = 0;
            ok = 0;
        } else {
            rec->f20 = t;
            ok = 1;
        }
    }
    if (!ok) {
        return 0;
    }
    i = 0;
    do {
        w = (int)rec->w[i];
        if (w == 0) {
            ok2 = 0;
        } else {
            rec->w[i] = (Target *)(D_001F5E14 + w);
            ok2 = 1;
        }
        if (!ok2) {
            return 0;
        }
        rec->w[i]->b61 = rec->w[i]->b61 & 0xFE;
        i++;
    } while (i < 6);
    j = 0;
    do {
        x = (int)rec->list[j];
        if (x == 0) {
            ok3 = 0;
        } else {
            t2 = (Target *)(D_001F5E14 + x);
            if (*(int *)((char *)t2 + 0x40) == 0) {
                rec->list[j] = 0;
                ok3 = 0;
            } else {
                rec->list[j] = t2;
                ok3 = 1;
            }
        }
        if (!ok3) {
            return 0;
        }
        u = rec->list[j];
        u->flags = u->flags | 0x430;
        if (u->type->vt->notify != 0) {
            u->type->vt->notify(u);
        }
        j++;
    } while (j < 2);
    o->flags = o->flags | 0x10;
    func_1632D0((char *)rec->f20, (char *)o, (int)func_18CD40);
    return 1;
}
