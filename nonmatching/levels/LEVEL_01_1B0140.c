/* LEVEL_01 0x1B0140. SkillPoint_L01 update callback. The pinned
   USA link gives 596 bytes for a 580-byte body, with 138 differing
   words from +4. Reopen by recovering how the retail states
   converge on the counter check. The text identifier is passed
   as an integer through the notification wrappers. */

typedef struct PointTrigger PointTrigger;
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    PointTrigger *enter_first;
    PointTrigger *leave_first;
    PointTrigger *finish_first;
    PointTrigger *enter_second;
    PointTrigger *leave_second;
    PointTrigger *finish_second;
} SkillPointTriggers;

typedef struct {
    char reserved[0x45];
    unsigned char phase;
    char reserved_46[0xe];
    SkillPointTriggers *triggers;
} LevelObject;

typedef struct {
    char reserved[0x30];
    Vec3 position;
} PlayerObject;

typedef struct {
    char reserved[0x59c];
    PlayerObject *object;
} PlayerState;

typedef struct {
    unsigned int start_frame;
    unsigned char second_invalid;
    char reserved_05[3];
    unsigned char count;
} SkillPointState;

extern PlayerState D_00235140;
extern unsigned int D_001F3FB8;
extern SkillPointState D_00230F30;
extern char D_00227218[];

extern unsigned int func_0274B0(int index, unsigned int bit);
extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern int func_084708(PointTrigger *trigger, const Vec3 *position);
extern void func_0B8F68(const char *notice, int text_id);

void func_1B0140(LevelObject *object)
{
    SkillPointTriggers *triggers = object->triggers;

    switch (object->phase) {
    case 0:
        if (!func_0274B0(0x77, 0) &&
            func_084708(triggers->enter_first, &D_00235140.object->position)) {
            D_00230F30.start_frame = D_001F3FB8;
            object->phase = 1;
            return;
        }
        if (!func_0274B0(0x77, 1) &&
            func_084708(triggers->enter_second, &D_00235140.object->position)) {
            unsigned int start = D_001F3FB8;
            D_00230F30.second_invalid = 0;
            D_00230F30.start_frame = start;
            object->phase = 2;
        }
        return;
    case 1:
        if (func_084708(triggers->finish_first, &D_00235140.object->position)) {
            if (D_001F3FB8 - D_00230F30.start_frame >= 2760)
                goto reset;
            func_0B8F68(D_00227218, 696);
            func_0274D0(0x77, 0xff, 0);
            object->phase = 0;
        }
        if (D_001F3FB8 - D_00230F30.start_frame >= 2760)
            goto reset;
        if (func_084708(triggers->leave_first, &D_00235140.object->position))
            goto reset;
        break;
    case 2:
        if (func_084708(triggers->finish_second, &D_00235140.object->position)) {
            if (!D_00230F30.second_invalid) {
                func_0B8F68(D_00227218, 696);
                func_0274D0(0x77, 0xff, 1);
            }
            goto reset;
        }
        if (D_00230F30.second_invalid ||
            func_084708(triggers->leave_second, &D_00235140.object->position))
            goto reset;
        break;
    default:
        return;
    }
    goto check_count;

reset:
    object->phase = 0;
check_count:
    if (!func_0274B0(0x77, 2) && D_00230F30.count >= 26) {
        func_0B8F68(D_00227218, 696);
        func_0274D0(0x77, 0xff, 2);
    }
}
