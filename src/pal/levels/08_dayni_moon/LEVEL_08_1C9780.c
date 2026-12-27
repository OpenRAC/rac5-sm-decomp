/* RAC5 role
 * Symbol: func_1C9780
 * Name: LowerLinkedObject
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: high
 * Behavior: Responds to partner state two or three by descending one unit. Increases the
 *   drop per frame by about 0.016 and limits the last drop to the distance left.
 * Evidence: The Y coordinate and remaining travel decrease together. The saved substate
 *   selects another wait or a return to idle.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1CAC68
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad00[4];
    int f04;
    char pad08[0x30];
    float f38;
} Aux;

typedef struct {
    char pad00[0x45];
    unsigned char state;
} Other;

typedef struct {
    Other *other;
} Holder;

typedef struct {
    char pad00[0x34];
    float f34;
    char pad38[0xD];
    unsigned char state;
    unsigned char b46;
    char pad47[0xD];
    Holder *holder;
    Aux *aux;
    char pad5C[0x14];
    float f70;
} Obj;

void func_1C9780(Obj *o)
{
    Holder *h = o->holder;
    Aux *a = o->aux;
    unsigned char s;

    switch (o->state) {
    case 1:
        s = h->other->state;
        if (s == 3) {
            o->b46 = 0;
            o->state = 2;
            a->f04 = 1;
            a->f38 = 0.0f;
            o->f70 = 1.0f;
        } else if (s == 2) {
            o->state = 2;
            o->b46 = 1;
            a->f38 = 0.0f;
            o->f70 = 1.0f;
        }
        break;
    case 2:
        a->f38 = a->f38 + (0.011111112f * STEP * STEP);
        if (o->f70 <= a->f38) {
            o->f34 = o->f34 - o->f70;
            if (o->b46 == 1) {
                o->state = 1;
            } else {
                o->state = 0;
            }
        } else {
            o->f70 = o->f70 - a->f38;
            o->f34 = o->f34 - a->f38;
        }
        break;
    }
}
