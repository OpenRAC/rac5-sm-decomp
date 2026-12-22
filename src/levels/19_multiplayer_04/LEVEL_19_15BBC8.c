/* RAC5 role
 * Symbol: func_15BBC8
 * Name: TryAttachToNearbyActor
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Shuts the object down with func_06F9A8 and returns 0 when its
 *   height is zero or less. Otherwise looks for an actor near the object with
 *   func_15D040, stores it, and when one was found changes to state 6, stores
 *   the result of func_15D0C0 for the actor and returns 1. Returns 0 when none
 *   was found.
 * Evidence: The height is the float at 0x34. func_15D040 walks a list and
 *   returns the first actor that its test accepts, and func_15B170 changes the
 *   state of the object. What the object is has not been established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15BBC8; one complete USA placement
 */

/* LEVEL_19.REL:0x15BBC8 */
struct Obj15BBC8 {
    char pad_00[0x34];
    float f_34;
    char pad_38[0x20];
    char *p_58;
};

struct Rec15BBC8 {
    char pad_00[0x98];
    char *p_98;
    char pad_9C[0x4];
    char *p_A0;
    char pad_A4[0x4];
    unsigned char b_A8;
};

void func_06F9A8(struct Obj15BBC8 *o, int unused);
int func_15D040(char *a, int b);
void func_15B170(struct Obj15BBC8 *o, int a, int b);
unsigned char func_15D0C0(char *a);

int func_15BBC8(struct Obj15BBC8 *o)
{
    struct Rec15BBC8 *q;
    int r;

    q = (struct Rec15BBC8 *)o->p_58;
    if (o->f_34 <= 0.0f) {
        func_06F9A8(o, 1);
        return 0;
    }
    r = func_15D040((char *)o + 0x30, *(int *)(q->p_A0 + 0xFC));
    q->p_98 = (char *)r;
    if (r != 0) {
        func_15B170(o, 6, 0);
        q->b_A8 = func_15D0C0(q->p_98);
        return 1;
    }
    return 0;
}
