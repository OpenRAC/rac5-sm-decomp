/* USA LEVEL_01.REL:0x04DAA0, 44-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0, reproduces all 44 bytes.
 * Stores the pose index and forwards it with the blend factor.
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

extern void func_07CB58(PoseObject *object, float blend, unsigned int index);

int func_04DAA0(Record *record, float blend, unsigned int index)
{
    record->pose_index = index;
    func_07CB58(record->pose, blend, index);
    return 1;
}
