/* RAC5 role
 * Symbol: func_1A2C18
 * Name: ActivateLevel02StatueCutscene
 * Kind: descriptive
 * Subsystem: Moby / Level02StatueCutscene
 * Confidence: high
 * Behavior: Turns four stored offsets of the object's record into addresses
 *   and returns 0 at the first missing one. Then multiplies the record's rate
 *   by one thirtieth and returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of Level02StatueCutscene.
 *   Each offset is added to the global base. The last two are cleared when the
 *   target's word at +0x40 is zero. The factor 0.0333 is consistent with a
 *   per-second rate stepped at 30 Hz.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A2C18; one complete USA placement
 */

/* LEVEL_02.REL:0x1A2C18 */
extern int D_0021BD54;

typedef struct {
    int w00;
    int w04;
    int w08;
    int w0C;
    char pad10[4];
    float rate;
} Rec;

typedef struct {
    char pad00[0x54];
    Rec *rec;
} Owner;

static __inline__ int Fix(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_0021BD54 + *p;
    return 1;
}

static __inline__ int FixChecked(int *p)
{
    int t;

    if (*p == 0) {
        return 0;
    }
    t = D_0021BD54 + *p;
    if (*(int *)(t + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = t;
    return 1;
}

int func_1A2C18(Owner *o)
{
    Rec *r = o->rec;

    if (Fix(&r->w00) == 0) {
        return 0;
    }
    if (Fix(&r->w04) == 0) {
        return 0;
    }
    if (FixChecked(&r->w08) == 0) {
        return 0;
    }
    if (FixChecked(&r->w0C) != 0) {
        r->rate = r->rate * 0.03333333507180214f;
        return 1;
    }
    return 0;
}
