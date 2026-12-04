/* USA LEVEL_01.REL:0x04DA70, 44-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0, reproduces all 44 bytes.
 * Stores the pose index and forwards two floats and the integer arguments.
 * Local links also reproduce the other 19 placements with reviewed bindings.
 * Reopen when the placement bindings and caller return declarations can be
 * integrated and checked by the full level gate.
 */
typedef struct PoseObject PoseObject;

typedef struct {
    char pad00[0x36c];
    unsigned int pose_index;
    char pad370[0x22c];
    PoseObject *pose;
} Record;

extern void func_07CD28(PoseObject *object, unsigned int index, float blend,
                       int first, int second, float rate);

int func_04DA70(Record *record, unsigned int index, float blend, int first, int second, float rate)
{
    record->pose_index = index;
    func_07CD28(record->pose, index, blend, first, second, rate);
    return 1;
}
