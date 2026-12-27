/* RAC5 role
 * Symbol: func_176420
 * Name: ChooseIdleTransition
 * Kind: descriptive
 * Subsystem: Animation
 * Confidence: medium
 * Behavior: Returns a transition code for pending flags or motion. Otherwise, in mode
 *   four, alternates idle choices at random intervals of two to six seconds.
 * Evidence: The timer falls by 1/25 second. On expiry func_1730A0 selects five or six
 *   with a blend of 0.15 and the routine still returns -1.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x177778
 */
struct Timer {
    char pad00[4];
    float f04;
};

struct Obj {
    char pad00[0x74];
    unsigned int w74;
    unsigned int w78;
    float f7C;
    char pad80[0x70];
    int wF0;
};

extern int rand(void);

extern int func_173020(char *object);
extern void func_1730A0(struct Obj *o, int kind, float a, float b);

static __inline__ float RandRange(float low, float span)
{
    return (float)rand() * 4.656613e-10f * span + low;
}

int func_176420(struct Timer *t, struct Obj *o)
{
    if (o->w78 & 0x4000) {
        return 2;
    }
    if (o->w78 & 0x8000) {
        return 5;
    }
    if (0.0001f < o->f7C) {
        return 1;
    }
    if (o->w74 & 0x2000) {
        if (o->wF0 > 0) {
            return 6;
        }
    }
    if (func_173020((char *)o) != 4) {
        return -1;
    }
    if (t->f04 < 0.0f) {
        func_1730A0(o, (rand() & 1) + 5, 0.0f, 0.15f);
        t->f04 = RandRange(2.0f, 4.0f);
    } else {
        t->f04 = t->f04 - (1.0f / 25.0f);
    }
    return -1;
}
