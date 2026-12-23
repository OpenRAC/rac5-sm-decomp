/* RAC5 role
 * Symbol: func_1B3558
 * Name: DrawShieldBubble
 * Kind: inferred
 * Subsystem: Moby / ShieldBubble
 * Confidence: high
 * Behavior: Draws an actor through one of two mesh renderers. It first
 *   updates the actor matrix with func_1B3768, then looks at the type word of
 *   the model of its current part. For type 0x10000004 it sets the alpha and
 *   five render states, draws the model with func_085E58 using the inverted
 *   material mask, and restores one state. For type 0x10000006 it calls the
 *   morph mesh renderer func_1B2C30. Other types draw nothing.
 * Evidence: func_085E58 accepts only type 0x10000004 and func_1B2C30 only
 *   type 0x10000006. The function lies between the methods of the ShieldBubble
 *   class and shares its state layout; no direct reference to it was found, so
 *   the class is an inference.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B3558; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B3558 */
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

extern void func_1B3768(Actor *actor);
extern void func_0A6970(int alpha);
extern void func_0A1CD8(int on);
extern void func_0A1A28(int state);
extern void func_0A1A48(int state);
extern void func_0A3D58(void);
extern void func_085E58(Actor *actor, Model *model, int index, unsigned int mask, int materials, int special, int lights);
extern void func_1B2C30(const Actor *actor, const Model *model);

static inline Model *GetModel(Actor *actor)
{
    return actor->set->parts[actor->part].model;
}

void func_1B3558(Actor *actor)
{
    func_1B3768(actor);
    if (GetModel(actor)->kind == 0x10000004) {
        func_0A6970(255);
        func_0A1CD8(1);
        func_0A1A28(10);
        func_0A1A48(11);
        func_0A1A48(12);
        func_0A1A48(13);
        func_0A1A48(14);
        func_0A3D58();
        func_085E58(actor, GetModel(actor), 0, ~actor->materials, 1, 0, 1);
        func_0A1CD8(0);
    } else if (GetModel(actor)->kind == 0x10000006) {
        func_1B2C30(actor, GetModel(actor));
    }
}
