/* RAC5 role
 * Symbol: func_177270
 * Name: ResetTimedObject
 * Kind: descriptive
 * Subsystem: Level initializers
 * Confidence: high
 * Behavior: Clears five words of local state and starts a 50 frame timer. Always returns
 *   success.
 * Evidence: The five consecutive stores use the attached record while the timer belongs
 *   to the owner.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1785D0
 */
typedef struct {
    int w0;
    int w4;
    int w8;
    int wC;
    int w10;
} Sub;

typedef struct {
    char pad00[0x58];
    Sub *sub;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

int func_177270(Obj *o)
{
    Sub *s;

    s = o->sub;
    s->w0 = 0;
    s->w4 = 0;
    s->w8 = 0;
    s->wC = 0;
    s->w10 = 0;
    o->f70 = 50.0f;
    return 1;
}
