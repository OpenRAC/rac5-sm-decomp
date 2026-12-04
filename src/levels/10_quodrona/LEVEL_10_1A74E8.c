/* Refresh the two pose matrices before marking the spinning object's record ready. */
typedef struct {
    int state;
    float firstPose[16];
    float secondPose[16];
    float angleLimit;
    float step;
    float initialHeight;
    unsigned char posesReady;
} SpinRecord;

typedef struct {
    char pad00[0x58];
    SpinRecord *record;
} SpinObject;

extern float func_07D5E8(void *object, void *pose, int joint);

void func_1A74E8(void *argument)
{
    SpinObject *object = argument;
    SpinRecord *record = object->record;

    func_07D5E8(object, record->firstPose, 22);
    func_07D5E8(object, record->secondPose, 4);
    record->posesReady = 1;
}
