/* RAC5 role
 * Symbol: func_17E448
 * Name: UpdateHeadSpawner
 * Kind: descriptive
 * Subsystem: Enemies / Head spawner
 * Confidence: medium
 * Behavior: Per-frame update of the head spawner. It waits in state 0 until
 *   its owner reaches state 2. When the owner is in state 6 it arms all six
 *   entries again and resets its clock and state; when the owner is in state 5
 *   it removes itself. Otherwise it advances the clock and, for each armed
 *   entry that has a path and whose time has come, spawns a head object,
 *   starts it on the path and stores it in the first of the owner's eight free
 *   child slots. If no slot is free it disarms the entry and stops.
 * Evidence: The class table of this module lists the body as
 *   Lvl06HeadSpawner::update. The class id 0x658B25ED is searched in the
 *   records of D_001F5990 before func_076150 creates the object, and
 *   func_1B02A8 receives the path and three values of the owner's data. The
 *   meaning of those three values is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17E448; one complete USA placement
 */

/* LEVEL_06.REL:0x17E448 */
typedef struct Obj Obj;
typedef struct Spawner Spawner;
typedef struct Children Children;

typedef struct Model {
    char pad_00[0xC];
    int animated;
} Model;

typedef struct Path {
    char pad_00[4];
    Model *model;
} Path;

struct Children {
    int a;
    int pad_04;
    int b;
    int c;
    Obj *heads[8];
};

struct Spawner {
    float time[6];
    Path *path[6];
    Obj *owner;
    float rate;
    unsigned char armed[6];
};

struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    void *data;
    char pad_58[0x18];
    float clock;
};

typedef struct ClassRec {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} ClassRec;

typedef struct ClassTable {
    char pad_00[0x34];
    ClassRec *recs;
    unsigned int count;
} ClassTable;

extern ClassTable *D_001F5990;

extern void func_076268(Obj *o, int mode);
extern Obj *func_076150(ClassRec *rec, int key, Obj *parent, int flags);
extern void func_1B02A8(Obj *o, int b, int a, int c, Path *path, int animated);

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F5990->count; i++) {
        if (D_001F5990->recs[i].id == id)
            return &D_001F5990->recs[i];
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, int key, Obj *parent, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0)
        return 0;
    return func_076150(rec, key, parent, flags);
}

void func_17E448(Obj *o)
{
    Spawner *sp = (Spawner *)o->data;
    Children *children;
    Obj *head;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    if (o->state == 0) {
        if (sp->owner->state == 2)
            o->state = 1;
        return;
    }
    if (sp->owner->state == 6) {
        for (j = 0; j < 6; j++)
            sp->armed[j] = 1;
        o->clock = 0.0f;
        o->state = 0;
        return;
    }
    if (sp->owner->state == 5) {
        func_076268(o, 1);
        return;
    }
    o->clock += sp->rate * 0.033333335f;
    for (i = 0; i < 6; i++) {
        if (sp->path[i] != 0 && o->clock >= sp->time[i] && sp->armed[i]) {
            children = (Children *)sp->owner->data;
            for (k = 0; k < 8; k++) {
                if (children->heads[k] == 0)
                    break;
            }
            if (k == 8) {
                sp->armed[i] = 0;
                return;
            }
            head = Spawn(0x658B25ED, 0x34965B3D, o, 0xFF);
            if (head != 0) {
                func_1B02A8(head, children->b, children->a, children->c, sp->path[i], sp->path[i]->model->animated != 0);
                children->heads[k] = head;
            }
            sp->armed[i] = 0;
        }
    }
}
