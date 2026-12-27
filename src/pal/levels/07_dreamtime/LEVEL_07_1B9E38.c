/* RAC5 role
 * Symbol: func_1B9E38
 * Name: ActivateSetCamera
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Rejects a missing main link and rebases the supplied links. Clears the
 *   optional link if its object has no resource, scales the timing parameter by 30/25
 *   and returns success.
 * Evidence: The SetCamera activation callback adds D_0021B094 to each nonzero offset.
 *   Only the optional object gets the resource check. The timing units are uncertain.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1BB328
 */
typedef struct {
    int w0;
    char pad04[0x1C - 4];
    int w1C;
    char pad20[0x28 - 0x20];
    float f28;
} Rec;

typedef struct {
    char pad00[0x54];
    Rec *rec;
} Obj;

extern int D_0021B094;

int func_1B9E38(Obj *o)
{
    Rec *r;
    int v;
    int ok;
    int t;

    r = o->rec;
    v = r->w0;
    if (v == 0) {
        ok = 0;
    } else {
        r->w0 = D_0021B094 + v;
        ok = 1;
    }
    if (!ok)
        return 0;
    if (r->w1C != 0) {
        t = D_0021B094 + r->w1C;
        if (*(int *)(t + 0x40) == 0)
            r->w1C = 0;
        else
            r->w1C = t;
    }
    r->f28 = r->f28 * 0.5f * 60.0f * (1.0f / 25.0f);
    return 1;
}
