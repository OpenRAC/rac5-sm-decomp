/* RAC5 role
 * Symbol: func_066030
 * Name: ExtendTrackedTimer
 * Kind: inferred
 * Subsystem: Object tracking
 * Confidence: medium
 * Behavior: Extends an existing timer up to 1500 or records a new object and
 *   replaces its callback.
 * Evidence: The count is checked against 16 and the old callback goes into
 *   D_0023A0B0. The timer purpose is inferred.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x066178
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
extern int D_001A4C94;
extern struct E D_001EC900[];
extern long long func_065FE0(struct Obj *o);
extern float *func_0662D8(struct Obj *o);
extern void func_066328(void);

void func_066030(int a, struct Obj *obj, int c, int d, float h)
{
    float *t;
    int *n;

    if (func_065FE0(obj) == 0)
        return;
    n = &D_001A4C94;
    if (*n != 16) {
        t = func_0662D8(obj);
        if (t != 0) {
            t[1] = t[1] + h * 0.25f;
            if (t[1] > 1500.0f) {
                t[1] = 1500.0f;
            }
        } else {
            D_001EC900[*n].obj = obj;
            D_001EC900[*n].b = h;
            D_001EC900[*n].a = h;
            D_001EC900[*n].old = obj->p->cb;
            D_001EC900[*n].c = d;
            D_001EC900[*n].d = a;
            D_001EC900[*n].e = c;
            obj->p->cb = (int)func_066328;
            (*n)++;
        }
    }
}
