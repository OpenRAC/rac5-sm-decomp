/* Reset the record and start or stop its positional sound on mode changes. */
typedef struct Voice Voice;

typedef struct SoundConfig {
    unsigned char reserved[0x14];
    float ratio[4];
} SoundConfig;

typedef struct SoundRecord {
    unsigned char reserved00[0x68];
    int w68;
    unsigned char reserved6C[4];
    int w70;
    int w74;
    unsigned char mode;
    unsigned char reserved79[0xF];
    Voice *voice;
    unsigned char reserved8C[0x8C];
    int w118;
} SoundRecord;

typedef struct Obj {
    unsigned char reserved[0x58];
    SoundRecord *record;
} Obj;

extern SoundConfig *D_003A02F8;
extern void func_081168(char *record);
extern void func_081000(Obj *object, int sound, Voice **voice, int loop, int c4, int b1,
                        unsigned char priority, int b0, float f0, float f1, float f2, float f3);

void func_19D558(Obj *object, int mode)
{
    SoundRecord *record = object->record;

    if (record->mode != mode) {
        record->w68 = 0;
        record->w70 = 0;
        record->w74 = 0;
        record->mode = mode;
        if (mode) {
            func_081168((char *)record->voice);
        } else {
            SoundConfig *config = D_003A02F8;
            if (config) {
                func_081000(object, (int)config, &record->voice, 0, 0, 0, 0, 1,
                            config->ratio[0], config->ratio[1], config->ratio[2], config->ratio[3]);
            }
            record->w118 = 0;
        }
    }
}
