/* Sets the attached actor state and starts its optional positional sound.
 *
 * Isolated SN link: 124/120 bytes, first difference at +0x4.
 * Recover the initializer and sound argument live ranges before retrying the load and store schedule.
 */
typedef struct Obj Obj;
typedef struct Voice Voice;

typedef struct {
    unsigned char reserved_00[0x60];
    int timer;
} AttachmentState;

struct Obj {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0x12];
    AttachmentState *attachment;
    unsigned char reserved_5c[8];
    int flags;
    unsigned char reserved_68[8];
    int field_70;
};

typedef struct {
    unsigned char reserved_00[0x14];
    float ratios[4];
} Sound;

extern Sound *D_001F78CC;
extern void func_07E070(Obj *object, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);

void func_18AA48(Obj *object, unsigned char state)
{
    Sound *sound;

    object->state = state;
    object->field_70 = 0;
    object->flags &= ~0x10;
    object->attachment->timer = 25;

    sound = D_001F78CC;
    if (sound != 0)
        func_07E070(object, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->ratios[0], sound->ratios[1],
                    sound->ratios[2], sound->ratios[3]);
}
