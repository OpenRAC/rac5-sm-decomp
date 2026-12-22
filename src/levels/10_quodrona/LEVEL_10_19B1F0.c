/* RAC5 role
 * Symbol: func_19B1F0
 * Name: OttoChaseUpdate
 * Kind: descriptive
 * Subsystem: Otto / Chase
 * Confidence: high
 * Behavior: Deactivates the object when the global D_00238C90 is 4 or more.
 *   Otherwise it clears any of the four references in its record whose target
 *   has flag bits 1 or 2 set, loads the unscaled transform from the record and
 *   runs the state check and the state update. It then stores the new
 *   transform back in the record and scales the object transform by three.
 * Evidence: The body is the update callback of the OttoChase class.
 *   func_07CCA0 is the shared deactivation routine, func_19B898 and
 *   func_19B9A0 switch on the state byte, and func_124488 fills the three axis
 *   rows from a scale. The meaning of D_00238C90 is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19B1F0; one complete USA placement
 */

/* LEVEL_10.REL:0x19B1F0 */
typedef struct Mat {
    float a[4];
    float b[4];
    float c[4];
    float p[4];
} Mat;

typedef struct Ref {
    char pad_00[0x64];
    unsigned flags;
} Ref;

typedef struct Rec {
    char pad_00[0x40];
    Mat m;
    char pad_80[0x40];
    Ref *ref_C0;
    Ref *ref_C4;
    Ref *ref_C8;
    Ref *ref_CC;
} Rec;

typedef struct Obj {
    Mat m;
    char pad_40[0x18];
    Rec *rec;
} Obj;

extern int D_00238C90;
extern void func_07CCA0(Obj *o, int a);
extern void func_19B898(Obj *o);
extern void func_19B9A0(Obj *o);
extern void func_124488(float *a, float *b, float *c, float x, float y, float z);
extern void func_123238(Obj *o, Mat *m, Obj *p);

static __inline__ void CopyMat(Mat *d, Mat *s)
{
    d->c[0] = s->c[0];
    d->c[1] = s->c[1];
    d->c[2] = s->c[2];
    d->c[3] = s->c[3];
    d->a[0] = s->a[0];
    d->a[1] = s->a[1];
    d->a[2] = s->a[2];
    d->a[3] = s->a[3];
    d->b[0] = s->b[0];
    d->b[1] = s->b[1];
    d->b[2] = s->b[2];
    d->b[3] = s->b[3];
    d->p[0] = s->p[0];
    d->p[1] = s->p[1];
    d->p[2] = s->p[2];
    d->p[3] = s->p[3];
}

static __inline__ void MakeScale(float *a, float *b, float *c, float x, float y, float z)
{
    func_124488(a, b, c, x, y, z);
    c[3] = 0.0f;
    b[3] = 0.0f;
    a[3] = 0.0f;
}
void func_19B1F0(Obj *o)
{
    Rec *r;
    float a[4];
    float b[4];
    float c[4];
    float d[4];
    float *p;

    r = o->rec;
    if (D_00238C90 >= 4) {
        func_07CCA0(o, 1);
        return;
    }
    if (r->ref_C4 != 0 && (r->ref_C4->flags & 6)) {
        r->ref_C4 = 0;
    }
    if (r->ref_C0 != 0 && (r->ref_C0->flags & 6)) {
        r->ref_C0 = 0;
    }
    if (r->ref_C8 != 0 && (r->ref_C8->flags & 6)) {
        r->ref_C8 = 0;
    }
    if (r->ref_CC != 0 && (r->ref_CC->flags & 6)) {
        r->ref_CC = 0;
    }
    CopyMat(&o->m, &r->m);
    func_19B898(o);
    func_19B9A0(o);
    CopyMat(&r->m, &o->m);
    MakeScale(a, b, c, 3.0f, 3.0f, 3.0f);
    d[0] = 0.0f;
    p = d;
    p[3] = 1.0f;
    p[2] = 0.0f;
    p[1] = 0.0f;
    func_123238(o, (Mat *)a, o);
}
