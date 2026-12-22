/* RAC5 role
 * Symbol: func_15A108
 * Name: HandleTimedHitRequest
 * Kind: inferred
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles a request code for an object unless its settings disable
 *   it or it is already in state 0x19 or 0x1A. Code 10 removes the object and
 *   returns 3. Otherwise its timer is reduced by the time step. When it runs
 *   out the object is thrown with a speed pair chosen by the index and enters
 *   state 0x19, or is removed for code 11, and the result is 3. While time
 *   remains the result is 2, and a nonzero index also gives it a push and
 *   state 0x18.
 * Evidence: func_07C670 is the accepted tear-down of an active object,
 *   D_0021EA18 and D_0021EA28 hold the speed pairs, and func_0146C0 builds a
 *   horizontal direction. The meaning of the request codes is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15A108; one complete USA placement
 */

/* LEVEL_01.REL:0x15A108 */
typedef struct { char pad00[0x38]; int w38; char pad3C[4]; int w40; } Hdr;

typedef struct {
    char pad00[0x0C];
    float f0C;
} Sub;

typedef struct {
    char pad00[0x44];
    Sub sub;
    char pad50[0x74 - 0x44 - sizeof(Sub)];
    float f74;
    char pad78[0x80 - 0x78];
    unsigned char b80;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char b45;
    char pad46[0x54 - 0x46];
    Hdr *hdr;
    State *state;
} Obj;

extern float D_0021EA18[];
extern float D_0021EA28[];

extern void func_07C670(char *o, int a);
extern void func_0170C0(char *o, int a, int b, int c);
extern void func_1CDBC8(float, float, int a, int b, int c, void *, void *);
extern void func_0146C0(Sub *s, Obj *o, int a, int b, int c);
extern void func_15C260(char *o, unsigned char from, unsigned char to);

int func_15A108(Obj *o, int st, unsigned int i, int p3, int p4, int p5, float dt)
{
    Hdr *h;
    State *s;
    float f;
    float zero;
    Sub *sub;

    h = o->hdr;
    s = o->state;
    if (h->w40 != 0) {
        return 1;
    }
    if ((unsigned int)(o->b45 - 0x19) < 2 && st != 7) {
        return 1;
    }
    if (st == 10) {
        func_07C670((char *)o, 1);
        return 3;
    }
    if (st == 6 && 0.0f < s->f74) {
        func_0170C0((char *)o, 1, h->w38, s->b80);
    } else if (st == 7) {
        func_0170C0((char *)o, 0, h->w38, s->b80);
    }
    zero = 0.0f;
    f = s->f74 - dt;
    s->f74 = f;
    if (f <= zero) {
        if (st == 11) {
            func_07C670((char *)o, 1);
        } else {
            func_0170C0((char *)o, 0, h->w38, s->b80);
            ((int (*)(Sub *s, Obj *o, int a, int b, int c, float x, float y))func_1CDBC8)(&s->sub, o, p3, p4, p5, D_0021EA18[i], D_0021EA28[i]);
            func_15C260((char *)o, o->b45, 0x19);
        }
        return 3;
    }
    if (i != 0) {
        sub = &s->sub;
        func_0146C0(sub, o, p3, p4, p5);
        sub->f0C = zero;
        func_15C260((char *)o, o->b45, 0x18);
    }
    return 2;
}
