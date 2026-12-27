/* RAC5 role
 * Symbol: func_0774C8
 * Name: ExtendTrackedTimer
 * Kind: inferred
 * Subsystem: Object tracking
 * Confidence: medium
 * Behavior: Extends an existing timer up to 1500 or records a new object and
 *   replaces its callback.
 * Evidence: The count is checked against 16 and the old callback goes into
 *   D_002548C0. The timer purpose is inferred.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x077660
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
extern int D_0020F584;
extern struct E D_002548C0[];
extern long long func_077478(struct Obj *o);
extern float *func_077748(struct Obj *o);
extern void func_077798(void);

void func_0774C8(int a, struct Obj *obj, int c, int d, float h)
{
    float *t;
    int *n;

    if (func_077478(obj) == 0)
        return;
    n = &D_0020F584;
    if (*n != 16) {
        t = func_077748(obj);
        if (t != 0) {
            t[1] = t[1] + h * 0.25f;
            if (t[1] > 1500.0f) {
                t[1] = 1500.0f;
            }
        } else {
            D_002548C0[*n].obj = obj;
            D_002548C0[*n].b = h;
            D_002548C0[*n].a = h;
            D_002548C0[*n].old = obj->p->cb;
            D_002548C0[*n].c = d;
            D_002548C0[*n].d = a;
            D_002548C0[*n].e = c;
            obj->p->cb = (int)func_077798;
            (*n)++;
        }
    }
}
