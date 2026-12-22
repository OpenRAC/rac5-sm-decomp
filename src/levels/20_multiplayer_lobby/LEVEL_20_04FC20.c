/* RAC5 role
 * Symbol: func_04FC20
 * Name: RunPendingTransition
 * Kind: inferred
 * Subsystem: Actor / State
 * Confidence: medium
 * Behavior: Runs a pending actor transition, then consumes the request.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x04FC20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x04FC20 */
typedef struct PoseObject PoseObject;
typedef struct LaunchPose LaunchPose;

typedef struct {
    unsigned char pad00[0x108];
    unsigned short state;
    unsigned char pad10A[0x144 - 0x10A];
    float movement_scale;
    unsigned char pad148[0x1B8 - 0x148];
    float turn_speed;
    unsigned char pad1BC[0x36C - 0x1BC];
    int pose;
    unsigned char pad370[0x59C - 0x370];
    PoseObject *main_pose;
    unsigned char pad5A0[0x5AC - 0x5A0];
    PoseObject *secondary_pose;
} Actor;

typedef struct {
    unsigned char pad00[0x20];
    int pending_state;
    unsigned char pad24[8];
    int start_secondary;
} TransitionState;

extern TransitionState D_00143158;
extern LaunchPose D_0012DD40;
extern void func_05ECB0(PoseObject *, unsigned int, float, int, int, float);
extern void func_050E90(Actor *);
extern void func_054DE8(Actor *, LaunchPose *);

void func_04FC20(Actor *actor)
{
    if (D_00143158.pending_state == -1) {
        return;
    }

    switch (D_00143158.pending_state) {
    case 2:
        actor->pose = 4;
        func_05ECB0(actor->main_pose, 4, 0.15f, 0, 1, 0.0f);
        actor->turn_speed = 0.045f;
        break;
    case 3:
    case 4:
        func_05ECB0(actor->secondary_pose, 6, 0.25f, 0, 1, 0.0f);
        actor->pose = 5;
        func_05ECB0(actor->main_pose, 5, 0.15f, 0, 1, 0.0f);
        actor->movement_scale = 0.233338f;
        break;
    case 5:
        func_05ECB0(actor->secondary_pose, 6, 0.25f, 0, 1, 0.0f);
        actor->pose = 6;
        func_05ECB0(actor->main_pose, 6, 0.15f, 0, 1, 0.0f);
        actor->movement_scale = 0.233338f;
        break;
    case 6:
        actor->pose = 7;
        func_05ECB0(actor->main_pose, 7, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        actor->turn_speed = 0.030000001f;
        /* fall through */
    case 7:
        func_05ECB0(actor->secondary_pose, 6, 0.25f, 0, 1, 0.0f);
        actor->pose = 8;
        func_05ECB0(actor->main_pose, 8, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        actor->pose = 10;
        func_05ECB0(actor->main_pose, 10, 0.25f, 0, 1, 0.0f);
        break;
    case 11:
        actor->pose = 11;
        func_05ECB0(actor->main_pose, 11, 0.2f, 0, 1, 0.0f);
        if (D_00143158.start_secondary) {
            func_050E90(actor);
            func_05ECB0(actor->secondary_pose, 5, 0.2f, 0, 1, 0.0f);
        }
        break;
    case 12:
        func_054DE8(actor, &D_0012DD40);
        break;
    }

    actor->state = D_00143158.pending_state;
    D_00143158.pending_state = -1;
}
