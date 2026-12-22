/* RAC5 role
 * Symbol: func_029980
 * Name: InitScaledModelInstance
 * Kind: descriptive
 * Subsystem: Lightweight models / Instance setup
 * Confidence: medium
 * Behavior: Fills a lightweight model instance from a model resource and a
 *   part mask with func_0294D8, then stores three further words and a scale in
 *   the record.
 * Evidence: func_0294D8 receives the record, the resource and the mask
 *   unchanged. The three words are copied from the fourth argument to 0x4, and
 *   the float goes to 0x10. What the words stand for is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x029980, LEVEL_21.REL + 0x029980; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x029980 */
typedef struct {
    int w0;
    int w1;
    int w2;
} Rec12;

typedef struct {
    char pad[4];
    Rec12 r;
    float f;
} Obj029980;

extern void func_0294D8(Obj029980 *object, void *model, int group);

void func_029980(Obj029980 *a0, void *a1, int a2, Rec12 *a3, float f)
{
    func_0294D8(a0, a1, a2);
    a0->r = *a3;
    a0->f = f;
}
