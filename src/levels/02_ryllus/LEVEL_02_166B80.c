/* RAC5 role
 * Symbol: func_166B80
 * Name: ActivateHappyPlace
 * Kind: descriptive
 * Subsystem: Moby / CBHappyPlace
 * Confidence: high
 * Behavior: Relocates three offsets of the object's record. Returns 0 when
 *   one of the first two is missing, and records in a byte whether the third
 *   is absent. Squares a stored distance and gives six slots random values,
 *   then returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of CBHappyPlace. Each slot
 *   receives a random integer from 30 to 59 after the frame factors are
 *   applied. The second offset is cleared when its target's word at +0x40 is
 *   zero. Squaring suits a later squared-distance test, which is not checked
 *   here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x166B80; one complete USA placement
 */

/* LEVEL_02.REL:0x166B80 */
typedef struct {
    int w00;
    float f04;
    char pad08[0x18];
    int w20;
    int w24;
    int slots[6];
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char b45;
    char pad46[0xE];
    Rec *rec;
} Obj;

extern int D_0021BD54;
extern int rand(void);
extern unsigned int func_1FFF10(float x);

static __inline__ int RelocAny(int *p)
{
    int v = *p;

    if (v == 0) {
        return 0;
    }
    *p = D_0021BD54 + v;
    return 1;
}

static __inline__ int RelocChecked(int *p)
{
    int v = *p;
    int t;

    if (v == 0) {
        return 0;
    }
    t = D_0021BD54 + v;
    if (*(int *)(t + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = t;
    return 1;
}

int func_166B80(Obj *o)
{
    Rec *r;
    unsigned int i;

    r = o->rec;
    if (!RelocAny(&r->w00)) {
        return 0;
    }
    if (!RelocChecked(&r->w20)) {
        return 0;
    }
    if (!RelocAny(&r->w24)) {
        o->b45 = 1;
    } else {
        o->b45 = 0;
    }
    r->f04 = r->f04 * r->f04;
    for (i = 0; i < 6; i++) {
        r->slots[i] = func_1FFF10((float)((rand() % 30 + 30) * 2) * 0.016666999f * 30.0f);
    }
    return 1;
}
