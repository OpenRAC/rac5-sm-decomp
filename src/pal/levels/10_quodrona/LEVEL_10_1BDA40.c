/* RAC5 role
 * Symbol: func_1BDA40
 * Name: InitTimedTrigger
 * Kind: descriptive
 * Subsystem: Level initializers
 * Confidence: high
 * Behavior: Converts the delay to frames at 25 per second, resolves two object links and
 *   a volume, and starts in state zero.
 * Evidence: Invalid object links are cleared. The volume only needs a nonzero offset.
 *   func_1BDAE8 checks these links in order.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1BEF08
 */
typedef struct {
    float scale;
    int f04;
    int f08;
    int f0C;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    Rec *rec;
    char pad58[0x18];
    float f70;
} Obj;

extern int D_0020F9F4;

int func_1BDA40(Obj *o)
{
    Rec *rec = o->rec;
    int a;
    int b;
    int c;
    int ta;
    int tb;

    o->f70 = rec->scale * 25.0f;
    a = rec->f04;
    if (a != 0) {
        ta = D_0020F9F4 + a;
        if (*(int *)(ta + 0x40) == 0) {
            rec->f04 = 0;
        } else {
            rec->f04 = ta;
        }
    }
    b = rec->f08;
    if (b != 0) {
        tb = D_0020F9F4 + b;
        if (*(int *)(tb + 0x40) == 0) {
            rec->f08 = 0;
        } else {
            rec->f08 = tb;
        }
    }
    c = rec->f0C;
    if (c != 0) {
        rec->f0C = D_0020F9F4 + c;
    }
    o->state = 0;
    return 1;
}
