/* RAC5 role
 * Symbol: func_1B2188
 * Name: DrawShieldBubble
 * Kind: inferred
 * Subsystem: Moby / ShieldBubble
 * Confidence: high
 * Behavior: Draws an actor through one of two mesh renderers. It first
 *   updates the actor matrix with func_1B2398, then looks at the type word of
 *   the model of its current part. For type 0x10000004 it sets the alpha and
 *   five render states, draws the model with func_088D88 using the inverted
 *   material mask, and restores one state. For type 0x10000006 it calls the
 *   morph mesh renderer func_1B1990. Other types draw nothing.
 * Evidence: func_088D88 accepts only type 0x10000004 and func_1B1990 only
 *   type 0x10000006. The function lies between the methods of the ShieldBubble
 *   class and shares its state layout; no direct reference to it was found, so
 *   the class is an inference.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1B2188; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1B2188 */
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

extern void func_1B2398(Actor *actor);
extern void func_0AAA68(int alpha);
extern void func_0A5DD0(int on);
extern void func_0A5B20(int state);
extern void func_0A5B40(int state);
extern void func_0A7E50(void);
extern void func_088D88(Actor *actor, Model *model, int index, unsigned int mask, int materials, int special, int lights);
extern void func_1B1990(const Actor *actor, const Model *model);

static inline Model *GetModel(Actor *actor)
{
    return actor->set->parts[actor->part].model;
}

void func_1B2188(Actor *actor)
{
    func_1B2398(actor);
    if (GetModel(actor)->kind == 0x10000004) {
        func_0AAA68(255);
        func_0A5DD0(1);
        func_0A5B20(10);
        func_0A5B40(11);
        func_0A5B40(12);
        func_0A5B40(13);
        func_0A5B40(14);
        func_0A7E50();
        func_088D88(actor, GetModel(actor), 0, ~actor->materials, 1, 0, 1);
        func_0A5DD0(0);
    } else if (GetModel(actor)->kind == 0x10000006) {
        func_1B1990(actor, GetModel(actor));
    }
}
