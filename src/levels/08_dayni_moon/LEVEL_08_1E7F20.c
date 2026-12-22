/* RAC5 role
 * Symbol: func_1E7F20
 * Name: SpawnEntryForMode
 * Kind: descriptive
 * Subsystem: Actors / Spawning
 * Confidence: medium
 * Behavior: Runs only while the object is in mode 8 or 9. It tears down the
 *   linked object if there is one, then creates a new one with the function
 *   that matches the key of the current table entry and stores the result. Two
 *   of the keys share a function that creates nothing. It finally changes the
 *   object to mode 10.
 * Evidence: func_0845F8 tears down an active object, and func_147338,
 *   func_16AD18 and func_147308 each create an object from a keyed template.
 *   The key is read from the 0x34-byte entry selected by the byte at 0x44.
 *   func_1E82D0 receives the old and new mode.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E7F20; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1E7F20 */
typedef struct Ent {
    char pad[0x20];
    unsigned int key;
    char pad2[0x10];
} Ent;
typedef struct Tab {
    int pad;
    Ent *ents;
} Tab;
typedef struct Aux {
    char pad[0x160];
    int result;
    int src;
    void *old;
} Aux;
typedef struct Obj {
    char pad[0x40];
    Tab *tab;
    unsigned char idx;
    unsigned char mode;
    char pad3[0x12];
    Aux *aux;
} Obj;
extern void func_0845F8(void *p, int a);
extern int func_16A108(int a, unsigned int key);
extern int func_16AD18(int a);
extern int func_147338(void);
extern int func_147308(void);
extern void func_1E82D0(Obj *o, unsigned char old_mode, unsigned char mode);

void func_1E7F20(Obj *o)
{
    Aux *a;
    unsigned int key;

    if ((unsigned int)(o->mode - 8) < 2) {
        a = o->aux;
        if (a->old != 0) {
            func_0845F8(a->old, 1);
            a->old = 0;
        }
        key = o->tab->ents[o->idx].key;
        switch (key) {
        case 0x9B63BF4D:
            a->result = ((int (*)(int a))func_147338)(a->src);
            break;
        case 0x5A45D019:
            a->result = func_16AD18(a->src);
            break;
        case 0xD057AC67:
            a->result = ((int (*)(int a))func_147308)(a->src);
            break;
        case 0x71E93128:
        case 0x1585F42C:
            a->result = func_16A108(a->src, key);
            break;
        }
        func_1E82D0(o, o->mode, 10);
    }
}
