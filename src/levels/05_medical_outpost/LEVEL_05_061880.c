/* RAC5 role
 * Symbol: func_061880
 * Name: RunPendingTransition
 * Kind: inferred
 * Subsystem: Actor / State
 * Confidence: medium
 * Behavior: Runs a pending actor transition, then consumes the request.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x061880; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x061880 */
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

extern TransitionState D_00224E58;
extern LaunchPose D_00206D00;
extern void func_07A398(PoseObject *, unsigned int, float, int, int, float);
extern void func_062AF0(Actor *);
extern void func_066A20(Actor *, LaunchPose *);

void func_061880(Actor *actor)
{
    if (D_00224E58.pending_state == -1) {
        return;
    }

    switch (D_00224E58.pending_state) {
    case 2:
        actor->pose = 4;
        func_07A398(actor->main_pose, 4, 0.15f, 0, 1, 0.0f);
        actor->turn_speed = 0.045f;
        break;
    case 3:
    case 4:
        func_07A398(actor->secondary_pose, 6, 0.25f, 0, 1, 0.0f);
        actor->pose = 5;
        func_07A398(actor->main_pose, 5, 0.15f, 0, 1, 0.0f);
        actor->movement_scale = 0.233338f;
        break;
    case 5:
        func_07A398(actor->secondary_pose, 6, 0.25f, 0, 1, 0.0f);
        actor->pose = 6;
        func_07A398(actor->main_pose, 6, 0.15f, 0, 1, 0.0f);
        actor->movement_scale = 0.233338f;
        break;
    case 6:
        actor->pose = 7;
        func_07A398(actor->main_pose, 7, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        actor->turn_speed = 0.030000001f;
        /* fall through */
    case 7:
        func_07A398(actor->secondary_pose, 6, 0.25f, 0, 1, 0.0f);
        actor->pose = 8;
        func_07A398(actor->main_pose, 8, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        actor->pose = 10;
        func_07A398(actor->main_pose, 10, 0.25f, 0, 1, 0.0f);
        break;
    case 11:
        actor->pose = 11;
        func_07A398(actor->main_pose, 11, 0.2f, 0, 1, 0.0f);
        if (D_00224E58.start_secondary) {
            func_062AF0(actor);
            func_07A398(actor->secondary_pose, 5, 0.2f, 0, 1, 0.0f);
        }
        break;
    case 12:
        func_066A20(actor, &D_00206D00);
        break;
    }

    actor->state = D_00224E58.pending_state;
    D_00224E58.pending_state = -1;
}
