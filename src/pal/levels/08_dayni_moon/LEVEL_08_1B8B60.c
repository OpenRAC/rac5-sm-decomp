/* RAC5 role
 * Symbol: func_1B8B60
 * Name: StartTargetAnimation
 * Kind: descriptive
 * Subsystem: Animation / Selection
 * Confidence: high
 * Behavior: Starts animation two, enters state two and saves the target for a 375-frame
 *   interval. Initializes the scale to 25 and returns one.
 * Evidence: The scale uses the full remaining fraction times 22.5 plus 2.5. The target
 *   type is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1BA028
 */
typedef struct Link {
    char pad_00[0x54];
    void *target;
    char pad_58[8];
    float scale;
} Link;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char b45;
    char pad_46[0x12];
    Link *link;
    char pad_5C[0x14];
    float timer;
} Obj;

extern void func_084C98(Obj *o, int a, int b, int c, float f, float g);

int func_1B8B60(Obj *o, void *target)
{
    Link *link = o->link;

    func_084C98(o, 2, 0, 1, 0.15000000596046448f, 0.0f);
    o->b45 = 2;
    o->timer = 375.0f;
    link->target = target;
    o->link->scale = o->timer / 375.0f * 22.5f + 2.5f;
    return 1;
}
