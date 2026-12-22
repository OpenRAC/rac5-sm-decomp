/* RAC5 role
 * Symbol: func_1AE2F8
 * Name: SpawnEntryForMode
 * Kind: descriptive
 * Subsystem: Actors / Spawning
 * Confidence: medium
 * Behavior: Runs only while the object is in mode 8 or 9. It tears down the
 *   linked object if there is one, then creates a new one with the function
 *   that matches the key of the current table entry and stores the result. Two
 *   of the keys share a function that creates nothing. It finally changes the
 *   object to mode 10.
 * Evidence: func_079CF8 tears down an active object, and func_1318A0,
 *   func_1317B0 and func_163E00 each create an object from a keyed template.
 *   The key is read from the 0x34-byte entry selected by the byte at 0x44.
 *   func_1AE4D8 receives the old and new mode.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AE2F8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1AE2F8 */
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
extern void func_079CF8(void *p, int a);
extern int func_131790(void);
extern int func_1317B0(void);
extern int func_1318A0(void);
extern int func_163E00(int a);
extern void func_1AE4D8(Obj *o, unsigned char old_mode, unsigned char mode);

void func_1AE2F8(Obj *o)
{
    Aux *a;
    unsigned int key;

    if ((unsigned int)(o->mode - 8) < 2) {
        a = o->aux;
        if (a->old != 0) {
            func_079CF8(a->old, 1);
            a->old = 0;
        }
        key = o->tab->ents[o->idx].key;
        switch (key) {
        case 0x9B63BF4D:
            a->result = ((int (*)(int a))func_1318A0)(a->src);
            break;
        case 0x5A45D019:
            a->result = ((int (*)(int a))func_1317B0)(a->src);
            break;
        case 0xD057AC67:
            a->result = func_163E00(a->src);
            break;
        case 0x71E93128:
        case 0x1585F42C:
            a->result = ((int (*)(int a, unsigned int key))func_131790)(a->src, key);
            break;
        }
        func_1AE4D8(o, o->mode, 10);
    }
}
