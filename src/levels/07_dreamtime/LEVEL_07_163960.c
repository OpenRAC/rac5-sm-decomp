/* RAC5 role
 * Symbol: func_163960
 * Name: ActivateScriptedCamera
 * Kind: descriptive
 * Subsystem: Challax / Scripted camera
 * Confidence: medium
 * Behavior: Turns the stored offsets of a camera record into addresses.
 *   Clears two of the linked records when they are not valid, registers
 *   func_164590 for the trigger object when that one is valid, clears the
 *   started byte of the state and returns 1.
 * Evidence: The class table names this function CutCamera::activate. The
 *   offsets are relative to D_0021B094 and a linked record counts as valid
 *   when its word at 0x40 is not zero. func_178540 receives the trigger
 *   object, this object and the function, and func_164590 starts the camera.
 *   The meaning of the first two links is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x163960; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x163960 */
extern int D_0021B094;

typedef struct {
    char pad00[4];
    int w4;
    int w8;
    int wC;
    char pad10[0x20 - 0x10];
    int w20;
} Rec;

typedef struct {
    char pad00[0x1C];
    char b1C;
} Aux;

typedef struct {
    char pad00[0x54];
    Rec *rec;
    Aux *aux;
} Owner;

extern void func_178540(char *object, char *member, int value);
extern void func_164590(void *object);

static __inline__ int FixChecked(int *p)
{
    int t;

    if (*p == 0) {
        return 0;
    }
    t = D_0021B094 + *p;
    if (*(int *)(t + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = t;
    return 1;
}

int func_163960(Owner *o)
{
    Rec *r;
    Aux *aux;
    int t;

    r = o->rec;
    aux = o->aux;
    if (r->w4 != 0) {
        r->w4 = D_0021B094 + r->w4;
    }
    if (r->w8 != 0) {
        r->w8 = D_0021B094 + r->w8;
    }
    if (r->wC != 0) {
        t = D_0021B094 + r->wC;
        if (*(int *)(t + 0x40) == 0) {
            r->wC = 0;
        } else {
            r->wC = t;
        }
    }
    if (FixChecked(&r->w20) != 0) {
        func_178540((char *)r->w20, (char *)o, (int)func_164590);
    }
    aux->b1C = 0;
    return 1;
}
