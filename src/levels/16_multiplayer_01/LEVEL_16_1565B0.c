/* USA LEVEL_16.REL [0x1565B0, 0x1566E0).
 * The pinned GNU EE -O2 -G0 route and SN linker reproduce all 304 bytes.
 * The actor update copies the bone vectors, scales the position, and
 * conditionally unlinks the state without clearing its next pointer.
 * The dispatcher supplies the actor, and the removal helper receives
 * the separate registration owner. Revisit with the reconciled callers
 * in the complete USA gate.
 */
typedef struct Actor Actor;
typedef struct ActorControl ActorControl;
typedef struct LinkNode LinkNode;
typedef struct RegistrarOwner RegistrarOwner;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int pad00[4];
    Vec3 basis;
    char pad1C[0x14];
    Vec3 position;
} BoneMatrix;

typedef struct {
    char pad00[0x10];
    float scale;
} ModelScale;

typedef struct {
    char pad00[0x1C];
    const ModelScale *model;
} ModelRef;

typedef struct {
    char pad00[4];
    const ModelRef *model;
    char pad08[0x2C];
} Variant;

typedef struct ActorClass {
    char pad00[4];
    const Variant *variants;
} ActorClass;

struct LinkNode {
    LinkNode *next;
    char pad04[0x10];
    LinkNode *previous;
};

typedef struct ActorState {
    LinkNode link;
    char pad18[0x2C];
    Vec3 position;
    char pad50[4];
    Vec3 basis;
    char pad60[0xC];
    unsigned char index;
} ActorState;

typedef struct ActorLink {
    RegistrarOwner *owner;
} ActorLink;

struct Actor {
    char pad00[0x40];
    const ActorClass *class_info;
    unsigned char variant;
    unsigned char mode;
    char pad46[2];
    ActorControl *control;
    char pad4C[8];
    ActorLink *link;
    ActorState *state;
};

extern char *ANIM_GetBoneMatrix__FUib(unsigned int index, int enabled) __asm__("func_07D270");
extern int func_06FB50(void *actor, int mode);
extern void func_17D240(Actor *actor, int short_effect);
extern void func_14B0E0(RegistrarOwner *owner, int index);

static __inline__ void copy_vector(Vec3 *dest, const Vec3 *src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

void func_1565B0(Actor *actor)
{
    ActorState *state = actor->state;
    ActorLink *link = actor->link;
    const BoneMatrix *matrix = (const BoneMatrix *)ANIM_GetBoneMatrix__FUib(0x27, 1);
    float x, y, z, scale;

    copy_vector(&state->position, &matrix->position);
    copy_vector(&state->basis, &matrix->basis);
    scale = actor->class_info->variants[actor->variant].model->model->scale;
    x = state->position.x * scale;
    y = state->position.y * scale;
    z = state->position.z * scale;
    state->position.z = z;
    state->position.x = x;
    state->position.y = y;

    if (actor->mode == 0x16 && func_06FB50(actor, 0)) {
        func_17D240(actor, 0);
        if (state->link.previous != 0) {
            state->link.previous->next = state->link.next;
            if (state->link.next != 0)
                state->link.next->previous = state->link.previous;
            state->link.previous = 0;
        }
        func_14B0E0(link->owner, state->index);
    }
}
