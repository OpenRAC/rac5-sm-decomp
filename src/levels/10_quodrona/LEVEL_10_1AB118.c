/* RAC5 role
 * Symbol: func_1AB118
 * Name: HandleHitWhileCharging
 * Kind: inferred
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Hit callback of an object. A hit from an object of the same
 *   class or of class 0x6513E0ED in state 0x18 or 0x19 arms the record once,
 *   stores the push direction and changes to state 0x1A; it returns 1 there
 *   and also when state 0x1A is already active. Every other hit is passed with
 *   all arguments to func_1E1D98 and its result is returned.
 * Evidence: func_1E1D98 takes the damage from the health of the object and
 *   returns 1, 2 or 3. func_014810 builds a horizontal direction and
 *   func_1AAB68 changes the state. That the two states are a charge is only a
 *   guess from the reaction to objects of the same class.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AB118; one complete USA placement
 */

/* LEVEL_10.REL:0x1AB118 */
typedef struct Tag {
    char pad00[0x24];
    unsigned int key;
} Tag;

typedef struct Sub {
    int w0;
    int w4;
    int w8;
    int wC;
} Sub;

typedef struct Rec {
    char pad00[0x28];
    Sub sub;
    char pad38[0x68 - 0x38];
    unsigned char armed;
} Rec;

typedef struct Obj {
    char pad00[0x40];
    Tag *tag;
    char pad44[1];
    unsigned char state;
    char pad46[0x58 - 0x46];
    Rec *rec;
} Obj;

typedef struct Hit {
    char pad00[0x40];
    Tag *tag;
} Hit;

extern void func_014810(Sub *dst, Obj *o, int a, int b, Hit *hit);
extern void func_1AAB68(Obj *o, int state);
extern int func_1E1D98(float damage, Obj *o, int p1, int p2, int a, int b, Hit *hit);

int func_1AB118(float damage, Obj *o, int p1, int p2, int a, int b, Hit *hit)
{
    Rec *rec = o->rec;
    Sub *d;

    if (hit != 0 && (hit->tag == o->tag || hit->tag->key == 0x6513E0EDu)) {
        if (o->state == 0x18 || o->state == 0x19) {
            if (rec->armed == 0) {
                d = &rec->sub;
                rec->armed = 0xF;
                func_014810(d, o, a, b, hit);
                d->wC = 0;
                func_1AAB68(o, 0x1A);
            }
            return 1;
        }
        if (o->state == 0x1A)
            return 1;
    }
    return func_1E1D98(damage, o, p1, p2, a, b, hit);
}
