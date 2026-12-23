/* RAC5 role
 * Symbol: func_065E40
 * Name: SetObjectBurning
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Sets an object on fire for the given time. An object that burns
 *   already gets a quarter of the new time in addition, up to 1800. Otherwise
 *   a new entry is added to a table of 16: the object, the time twice, two
 *   parameters, the owner of the effect and the old update callback, and the
 *   callback of burning objects is installed. Nothing happens when the object
 *   cannot burn or the table is full.
 * Evidence: func_065DF0 tells whether an object can take the effect,
 *   func_0660E8 finds the entry of an object, and func_066138 shows the fire,
 *   counts the time down and deals the damage. D_001A3B14 counts the entries
 *   of D_001EC780. The meaning of the single parameters is inferred from their
 *   use there.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x065E40; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x065E40 */
struct E {
    void *obj;
    float a;
    float b;
    int old;
    int c;
    int d;
    int e;
};
struct P { char pad[0xDC]; int cb; };
struct Obj { char pad[0x48]; struct P *p; };
extern int D_001A3B14;
extern struct E D_001EC780[];
extern long long func_065DF0(struct Obj *o);
extern float *func_0660E8(struct Obj *o);
extern void func_066138(void *object);

void func_065E40(int a, struct Obj *obj, int c, int d, float h)
{
    float *t;
    int *n;

    if (func_065DF0(obj) == 0)
        return;
    n = &D_001A3B14;
    if (*n != 16) {
        t = func_0660E8(obj);
        if (t != 0) {
            t[1] = t[1] + h * 0.25f;
            if (t[1] > 1800.0f) {
                t[1] = 1800.0f;
            }
        } else {
            D_001EC780[*n].obj = obj;
            D_001EC780[*n].b = h;
            D_001EC780[*n].a = h;
            D_001EC780[*n].old = obj->p->cb;
            D_001EC780[*n].c = d;
            D_001EC780[*n].d = a;
            D_001EC780[*n].e = c;
            obj->p->cb = (int)func_066138;
            (*n)++;
        }
    }
}
