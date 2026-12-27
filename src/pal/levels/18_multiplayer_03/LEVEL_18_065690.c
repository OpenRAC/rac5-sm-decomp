/* RAC5 role
 * Symbol: func_065690
 * Name: ExtendTrackedTimer
 * Kind: inferred
 * Subsystem: Object tracking
 * Confidence: medium
 * Behavior: Extends an existing timer up to 1500 or records a new object and
 *   replaces its callback.
 * Evidence: The count is checked against 16 and the old callback goes into
 *   D_0023A0B0. The timer purpose is inferred.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0657D8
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
extern int D_001A4F94;
extern struct E D_001ECB00[];
extern long long func_065640(struct Obj *o);
extern float *func_065938(struct Obj *o);
extern void func_065988(void);

void func_065690(int a, struct Obj *obj, int c, int d, float h)
{
    float *t;
    int *n;

    if (func_065640(obj) == 0)
        return;
    n = &D_001A4F94;
    if (*n != 16) {
        t = func_065938(obj);
        if (t != 0) {
            t[1] = t[1] + h * 0.25f;
            if (t[1] > 1500.0f) {
                t[1] = 1500.0f;
            }
        } else {
            D_001ECB00[*n].obj = obj;
            D_001ECB00[*n].b = h;
            D_001ECB00[*n].a = h;
            D_001ECB00[*n].old = obj->p->cb;
            D_001ECB00[*n].c = d;
            D_001ECB00[*n].d = a;
            D_001ECB00[*n].e = c;
            obj->p->cb = (int)func_065988;
            (*n)++;
        }
    }
}
