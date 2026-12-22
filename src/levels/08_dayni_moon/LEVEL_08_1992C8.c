/* RAC5 role
 * Symbol: func_1992C8
 * Name: HandleHitRequest
 * Kind: inferred
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles a request code for an object that is not already in
 *   states 10 to 12. Code 10 calls func_21D820 and func_21D890 with a factor
 *   of 0.1, tears the object down and returns 3. Otherwise the object's timer
 *   is reduced by the time step. When it runs out the object is thrown with
 *   func_20A188 and put into state 11, or for code 11 treated as for code 10,
 *   and the result is 3. While time remains the result is 2, and a nonzero
 *   third argument also gives it a push and state 9.
 * Evidence: func_0845F8 is the accepted tear-down of an active object,
 *   func_014EB8 builds a horizontal direction, and func_199AB0 receives the
 *   old and the new state byte. The meaning of the request codes and of the
 *   slot flag toggled by func_017980 for codes 6 and 7 is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1992C8; one complete USA placement
 */

/* LEVEL_08.REL:0x1992C8 */
typedef struct { char pad00[0xC]; float f0C; } Sub;

typedef struct {
    char pad00[0x2C];
    int w2C;
} Hdr;

typedef struct {
    char pad00[0x24];
    Sub sub24;
    char pad34[0xC];
    float timer;
    char pad44[2];
    unsigned char b46;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    Hdr *hdr;
    Rec *rec;
} Obj;

extern void func_017980(Obj *o, int on, int w, int b);
extern void func_014EB8(Sub *sub, Obj *o, int a, int b, int c);
extern void func_20A188(float f0, float f1, void *sub, Obj *o, int a, int b, int c);
extern void func_199AB0(Obj *o, int state, int to);
extern void func_21D820(Obj *o, float scale);
extern void func_21D890(float scale);
extern void func_0845F8(Obj *o, int on);

int func_1992C8(float dt, Obj *o, int st, int go, int a, int b, int c)
{
    Rec *rec;
    Hdr *hdr;
    float t;

    rec = o->rec;
    hdr = o->hdr;
    if ((unsigned char)(o->state - 10) < 3 && st != 7) {
        return 1;
    }
    if (st == 10) {
        func_21D820(o, 0.1f);
        func_21D890(0.1f);
        func_0845F8(o, 1);
        return 3;
    }
    if (st == 6 && rec->timer > 0.0f) {
        func_017980(o, 1, hdr->w2C, rec->b46);
    } else if (st == 7) {
        func_017980(o, 0, hdr->w2C, rec->b46);
    }
    t = rec->timer - dt;
    rec->timer = t;
    if (t <= 0.0f) {
        func_017980(o, 0, hdr->w2C, rec->b46);
        if (st == 11) {
            func_21D820(o, 0.1f);
            func_21D890(0.1f);
            func_0845F8(o, 1);
        } else {
            func_20A188(0.26666668f, 0.23333334922790527f, &rec->sub24, o, a, b, c);
            func_199AB0(o, o->state, 11);
        }
        return 3;
    }
    if (go != 0) {
        Sub *sub = &rec->sub24;
        func_014EB8(sub, o, a, b, c);
        sub->f0C = 0.0f;
        func_199AB0(o, o->state, 9);
    }
    return 2;
}
