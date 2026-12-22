/* RAC5 role
 * Symbol: func_037828
 * Name: PlaceSixPartsFromBones
 * Kind: descriptive
 * Subsystem: Animation / Attached parts
 * Confidence: medium
 * Behavior: For each of six part objects that is present, it reads the bone
 *   matrix whose number is in D_00217348 and copies it. With an overriding
 *   transform it places the part with that transform, and for part 1 it first
 *   adds two constants to the x and z translation of the override. Otherwise
 *   it scales the bone translation by the part model scale, places the part
 *   with the base transform, and adds the owner value at +0x994 to the height
 *   at +0x34 of the part.
 * Evidence: func_08C060 is the accepted bone matrix getter and func_123238
 *   combines the matrix with a transform into the part. The constants are read
 *   from D_001FD71C and D_001FD720. The class of the owner and the reason for
 *   the part 1 offset are not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x037828; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x037828 */
typedef struct { float m[16]; } M;
typedef struct { char pad0[0x10]; float v; } R;
typedef struct { char pad0[0x1C]; R *r; } Q;
typedef struct { char pad0[4]; Q *q; char pad8[0x34 - 8]; } T;
typedef struct { char pad0[4]; T *tab; } P;
typedef struct Obj {
    char pad0[0x34];
    float f34;
    char pad38[0x40 - 0x38];
    P *p;
    unsigned char idx;
} Obj;
typedef struct { char pad0[0x30]; float x; char pad34[4]; float z; } Tgt;
typedef struct {
    char pad0[0x5B8];
    Obj *arr[6];
    char pad5D0[0x994 - 0x5D0];
    float f994;
} H;
extern int D_00217348[];
extern float D_001FD71C[];
extern float D_001FD720[];
extern M *func_08C060(int h, int one);
extern void func_123238(Obj *o, M *m, void *t);

void func_037828(H *h, void *a, Tgt *t)
{
    unsigned int i;
    M *r;
    M m;
    Obj **slot = h->arr;

    for (i = 0; i < 6; i++, slot++) {
        if (*slot != 0) {
            r = func_08C060(D_00217348[i], 1);
            if (r != 0) {
                m = *r;
                if (t != 0) {
                    if (i == 1) {
                        t->x += D_001FD71C[0];
                        t->z += D_001FD720[0];
                    }
                    func_123238(*slot, &m, t);
                } else {
                    Obj *o = *slot;
                    float s = o->p->tab[o->idx].q->r->v;
                    m.m[12] *= s;
                    m.m[13] *= s;
                    m.m[14] *= s;
                    func_123238(o, &m, a);
                    (*slot)->f34 += h->f994;
                }
            }
        }
    }
}
