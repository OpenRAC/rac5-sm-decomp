/* RAC5 role
 * Symbol: func_066600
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
 * Evidence: func_0665B0 tells whether an object can take the effect,
 *   func_0668A8 finds the entry of an object, and func_0668F8 shows the fire,
 *   counts the time down and deals the damage. D_00197114 counts the entries
 *   of D_001DDA80. The meaning of the single parameters is inferred from their
 *   use there.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x066600; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x066600 */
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
extern int D_00197114;
extern struct E D_001DDA80[];
extern long long func_0665B0(struct Obj *o);
extern float *func_0668A8(struct Obj *o);
extern void func_0668F8(void *object);

void func_066600(int a, struct Obj *obj, int c, int d, float h)
{
    float *t;
    int *n;

    if (func_0665B0(obj) == 0)
        return;
    n = &D_00197114;
    if (*n != 16) {
        t = func_0668A8(obj);
        if (t != 0) {
            t[1] = t[1] + h * 0.25f;
            if (t[1] > 1800.0f) {
                t[1] = 1800.0f;
            }
        } else {
            D_001DDA80[*n].obj = obj;
            D_001DDA80[*n].b = h;
            D_001DDA80[*n].a = h;
            D_001DDA80[*n].old = obj->p->cb;
            D_001DDA80[*n].c = d;
            D_001DDA80[*n].d = a;
            D_001DDA80[*n].e = c;
            obj->p->cb = (int)func_0668F8;
            (*n)++;
        }
    }
}
