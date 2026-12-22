/* RAC5 role
 * Symbol: func_1A0790
 * Name: FollowWaypoints
 * Kind: descriptive
 * Subsystem: AI / Path movement
 * Confidence: high
 * Behavior: Moves an actor along the waypoints of its path. Inside the
 *   volume, or under the height in D_001DE3E4 with the goal near the path, it
 *   goes to the next waypoint once it is within 0.75 units of the present one;
 *   outside the volume it goes back when the path starts above that height. It
 *   returns 2 when the goal lies in an excluded volume, 1 after turning at an
 *   arrival, and otherwise the result of the movement call.
 * Evidence: The waypoint index is a byte of the actor's track record and is
 *   limited by the point count of the path. func_0810E8 is the point in volume
 *   test, func_1AC6A0 searches a list of such volumes, and func_02ECC8 is the
 *   movement step. The height in D_001DE3E4 is taken as a water height from
 *   its use only.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1A0790; one complete USA placement
 */

/* LEVEL_09.REL:0x1A0790 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int pad_00;
    Vec4 *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct {
    float x_00;
    float z_04;
    float heading_08[2];
    char pad_10[8];
    char *exclusions_18;
    char pad_1C[0x20];
    Path *path_3C;
    char *volume_40;
    int pad_44;
    unsigned char follows_path_48;
} Mover;

typedef struct {
    char pad_00[0xAE];
    unsigned char waypoint_AE;
} Track;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0xE];
    Mover *mover_54;
    Track *track_58;
} Actor;

typedef struct {
    char pad_000[0x348];
    float height_348;
} Water;

extern Water *D_001DE3E4;
extern float D_001F7440;

extern int func_0810E8(char *volume, float *point);
extern int func_015158(Vec4 *out, Path *path, float *point, int *segment, float *fraction, int a, int b);
extern void *func_1AC6A0(char *exclusions, float *point);
extern int func_1A0718(Actor *actor);
extern int func_02ECC8(Mover *mover, Actor *actor, char *out, int flags, float amount);
extern void func_013F10(Actor *actor, float *heading, Vec4 *direction, char *out);

static __inline__ Vec4 *GetPoint(Path *path, int index)
{
    return &path->points_04[index];
}

static __inline__ float DistanceSquared(Actor *actor, Vec4 *point)
{
    float x = actor->pos_30.x - point->x;
    float z = actor->pos_30.z - point->z;

    return x * x + z * z;
}

static __inline__ void SetTarget(Mover *mover, Vec4 *point)
{
    mover->x_00 = point->x;
    mover->z_04 = point->z;
}

int func_1A0790(Actor *actor, char *out, float *point)
{
    Mover *mover = actor->mover_54;
    Track *track = actor->track_58;
    Vec4 pos;

    if (mover->follows_path_48) {
        Path *path = mover->path_3C;
        float height = actor->state_45 != 11 ? D_001DE3E4->height_348 : 0.0f;
        int result;

        if (func_0810E8(mover->volume_40, point)) {
            if (track->waypoint_AE < path->count_14 - 1) {
                if (DistanceSquared(actor, GetPoint(path, track->waypoint_AE)) < 0.56f) {
                    track->waypoint_AE++;
                }
                SetTarget(mover, &path->points_04[track->waypoint_AE]);
            }
        } else if (track->waypoint_AE != 0 && path->points_04[0].y > height) {
            if (DistanceSquared(actor, GetPoint(path, track->waypoint_AE)) < 0.56f) {
                track->waypoint_AE--;
            }
            SetTarget(mover, &path->points_04[track->waypoint_AE]);
        } else {
            int moved = 0;

            if (height - actor->pos_30.y > 0.1f) {
                int segment = -1;
                float fraction = -1.0f;
                float x;
                float z;

                func_015158(&pos, path, point, &segment, &fraction, 0, 0);
                x = point[0] - pos.x;
                z = point[2] - pos.z;
                if (x * x + z * z < 6.76f) {
                    if (DistanceSquared(actor, GetPoint(path, track->waypoint_AE)) < 0.56f) {
                        track->waypoint_AE++;
                    }
                    SetTarget(mover, &path->points_04[track->waypoint_AE]);
                    moved = 1;
                }
            }
            if (!moved) {
                if (func_1AC6A0(mover->exclusions_18, point)) {
                    return 2;
                }
            }
        }
        result = func_02ECC8(mover, actor, out, func_1A0718(actor), D_001F7440);
        if (result == 2) {
            pos.x = mover->x_00 - actor->pos_30.x;
            pos.y = mover->z_04 - actor->pos_30.z;
            func_013F10(actor, mover->heading_08, &pos, out + 0xC);
            return 1;
        }
        return result;
    }
    return func_02ECC8(mover, actor, out, func_1A0718(actor), D_001F7440);
}
