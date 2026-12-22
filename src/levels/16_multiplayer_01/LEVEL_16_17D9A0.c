/* RAC5 role
 * Symbol: func_17D9A0
 * Name: ActivateVisibleObjective
 * Kind: descriptive
 * Subsystem: Moby / VisibleObjective
 * Confidence: high
 * Behavior: Returns -1 when func_112E00 reports a nonzero state. Relocates
 *   two offsets of the record and returns 0 when either is missing. Then
 *   writes one effect record per listed id at the object's position and
 *   returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of VisibleObjective.
 *   func_159930 writes an effect record into a queue and receives the id, the
 *   position at +0x30, a scale of 2.0 and func_17DB70 as callback. The source
 *   of the id list in func_115308 is not described here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17D9A0; one complete USA placement
 */

/* LEVEL_16.REL:0x17D9A0 */
extern int D_001B48A4;

typedef struct {
    int w0;
    int w4;
    int w8;
} Rec;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x54 - 0x3C];
    Rec *rec;
} Obj;

extern int func_112E00(void);
typedef int (*EffectRecordCallback)(void *object, int player);
struct EffectRecordQueue;

extern void func_115308(int *first, int *second);
extern void func_159930(struct EffectRecordQueue *queue, unsigned int group_index,
                        void *object, const float *position, float scale, unsigned int control,
                        EffectRecordCallback callback, unsigned int slot_index);
extern int func_17DB70(void *actor, int id);

static __inline__ int Fix(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_001B48A4 + *p;
    return 1;
}

static __inline__ int FixChecked(int *p)
{
    int t;

    if (*p == 0) {
        return 0;
    }
    t = D_001B48A4 + *p;
    if (*(int *)(t + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = t;
    return 1;
}

int func_17D9A0(Obj *o)
{
    int ids[4];
    int count;
    unsigned int i;
    Rec *r;
    int *p;

    r = o->rec;
    if (func_112E00() != 0) {
        return -1;
    }
    if (Fix(&r->w0) == 0) {
        return 0;
    }
    if (FixChecked(&r->w8) == 0) {
        return 0;
    }
    func_115308(ids, &count);
    p = ids;
    for (i = 0; i < count; i++) {
        func_159930((struct EffectRecordQueue *)r->w8, *p, o, o->pos, 2.0f, 0x4F, (EffectRecordCallback)func_17DB70, r->w4);
        p++;
    }
    return 1;
}
