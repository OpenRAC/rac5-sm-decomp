/* RAC5 role
 * Symbol: func_06EC28
 * Name: ExtendTrackedTimer
 * Kind: inferred
 * Subsystem: Object tracking
 * Confidence: medium
 * Behavior: Extends an existing timer up to 1500 or records a new object and
 *   replaces its callback.
 * Evidence: The count is checked against 16 and the old callback goes into
 *   D_00207530. The timer purpose is inferred.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x06ED60
 */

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
extern int D_001C94C4;
extern struct E D_00207530[];
extern long long func_06EBD8(struct Obj *o);
extern float *func_06EEA8(struct Obj *o);
extern void func_06EEF8(void);

void func_06EC28(int a, struct Obj *obj, int c, int d, float h)
{
    float *t;
    int *n;

    if (func_06EBD8(obj) == 0)
        return;
    n = &D_001C94C4;
    if (*n != 16) {
        t = func_06EEA8(obj);
        if (t != 0) {
            t[1] = t[1] + h * 0.25f;
            if (t[1] > 1500.0f) {
                t[1] = 1500.0f;
            }
        } else {
            D_00207530[*n].obj = obj;
            D_00207530[*n].b = h;
            D_00207530[*n].a = h;
            D_00207530[*n].old = obj->p->cb;
            D_00207530[*n].c = d;
            D_00207530[*n].d = a;
            D_00207530[*n].e = c;
            obj->p->cb = (int)func_06EEF8;
            (*n)++;
        }
    }
}
