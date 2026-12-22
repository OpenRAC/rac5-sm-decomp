/* RAC5 role
 * Symbol: func_1C95E8
 * Name: SpawnEntryForMode
 * Kind: descriptive
 * Subsystem: Actors / Spawning
 * Confidence: medium
 * Behavior: Runs only while the object is in mode 8 or 9. It tears down the
 *   linked object if there is one, then creates a new one with the function
 *   that matches the key of the current table entry and stores the result. Two
 *   of the keys share a function that creates nothing. It finally changes the
 *   object to mode 10.
 * Evidence: func_07E7F0 tears down an active object, and func_189FD0,
 *   func_138E30 and func_179958 each create an object from a keyed template.
 *   The key is read from the 0x34-byte entry selected by the byte at 0x44.
 *   func_1C9998 receives the old and new mode.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C95E8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1C95E8 */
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
extern void func_07E7F0(void *p, int a);
extern int func_138E10(void);
extern int func_138E30(void);
extern int func_189FD0(int a);
extern int func_179958(int a);
extern void func_1C9998(Obj *o, unsigned char old_mode, unsigned char mode);

void func_1C95E8(Obj *o)
{
    Aux *a;
    unsigned int key;

    if ((unsigned int)(o->mode - 8) < 2) {
        a = o->aux;
        if (a->old != 0) {
            func_07E7F0(a->old, 1);
            a->old = 0;
        }
        key = o->tab->ents[o->idx].key;
        switch (key) {
        case 0x9B63BF4D:
            a->result = func_189FD0(a->src);
            break;
        case 0x5A45D019:
            a->result = ((int (*)(int a))func_138E30)(a->src);
            break;
        case 0xD057AC67:
            a->result = func_179958(a->src);
            break;
        case 0x71E93128:
        case 0x1585F42C:
            a->result = ((int (*)(int a, unsigned int key))func_138E10)(a->src, key);
            break;
        }
        func_1C9998(o, o->mode, 10);
    }
}
