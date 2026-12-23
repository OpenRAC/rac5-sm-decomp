/* RAC5 role
 * Symbol: func_1D9000
 * Name: DrawShieldBubble
 * Kind: inferred
 * Subsystem: Moby / ShieldBubble
 * Confidence: high
 * Behavior: Draws an actor through one of two mesh renderers. It first
 *   updates the actor matrix with func_1D9210, then looks at the type word of
 *   the model of its current part. For type 0x10000004 it sets the alpha and
 *   five render states, draws the model with func_08DB40 using the inverted
 *   material mask, and restores one state. For type 0x10000006 it calls the
 *   morph mesh renderer func_1D8808. Other types draw nothing.
 * Evidence: func_08DB40 accepts only type 0x10000004 and func_1D8808 only
 *   type 0x10000006. The function lies between the methods of the ShieldBubble
 *   class and shares its state layout; no direct reference to it was found, so
 *   the class is an inference.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1D9000; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1D9000 */
typedef struct {
    int pad_00;
    unsigned int kind;
} Model;

typedef struct {
    int pad_00;
    Model *model;
    char pad_08[0x2C];
} Part;

typedef struct {
    int pad_00;
    Part *parts;
} PartSet;

typedef struct {
    char pad_00[0x40];
    PartSet *set;
    unsigned char part;
    char pad_45[0x2F];
    unsigned short materials;
} Actor;

extern void func_1D9210(Actor *actor);
extern void func_0B0150(int alpha);
extern void func_0AB4B8(int on);
extern void func_0AB208(int state);
extern void func_0AB228(int state);
extern void func_0AD538(void);
extern void func_08DB40(Actor *actor, Model *model, int index, unsigned int mask, int materials, int special, int lights);
extern void func_1D8808(const Actor *actor, const Model *model);

static inline Model *GetModel(Actor *actor)
{
    return actor->set->parts[actor->part].model;
}

void func_1D9000(Actor *actor)
{
    func_1D9210(actor);
    if (GetModel(actor)->kind == 0x10000004) {
        func_0B0150(255);
        func_0AB4B8(1);
        func_0AB208(10);
        func_0AB228(11);
        func_0AB228(12);
        func_0AB228(13);
        func_0AB228(14);
        func_0AD538();
        func_08DB40(actor, GetModel(actor), 0, ~actor->materials, 1, 0, 1);
        func_0AB4B8(0);
    } else if (GetModel(actor)->kind == 0x10000006) {
        func_1D8808(actor, GetModel(actor));
    }
}
