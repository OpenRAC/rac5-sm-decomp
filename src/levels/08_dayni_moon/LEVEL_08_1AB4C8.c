/* RAC5 role
 * Symbol: func_1AB4C8
 * Name: Level08Cutscene00Update
 * Kind: descriptive
 * Subsystem: Cutscenes / Level 8
 * Confidence: high
 * Behavior: Update of the first cutscene of level 8. Stage 0 waits until the
 *   hero enters the entry volume, then stops the spawner and the lift and
 *   hands the camera to func_1AB6F8 for 90 frames. Stage 1 keeps the spawner
 *   empty, moves the hero to the stored matrix and closes the door, and waits
 *   30 frames. Stage 2 gives the camera back, releases the spawner and turns
 *   the camera behind the hero. Stage 3 ends the cutscene when the hero enters
 *   the exit volume.
 * Evidence: The class table lists the body as the update slot of
 *   Level08Cutscene00. func_08C780 tests a point against a volume, func_001088
 *   is the engine function that sets the update callback of a camera system,
 *   func_08FE38 switches an engine mode mask, and func_0845F8 removes the
 *   object. The roles of the three linked objects are inferred from the
 *   functions that receive them.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AB4C8; one complete USA placement
 */

/* LEVEL_08.REL:0x1AB4C8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 rows[3];
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x20];
    Vec4 eye;
} CameraShot;

typedef struct {
    int count;
    char pad04[8];
    unsigned char released;
} SpawnerSetup;

typedef struct Volume Volume;

typedef struct {
    Matrix matrix;
    char pad40[0x14];
    SpawnerSetup *setup;
    char pad58[0xC];
    int flags;
} Object;

typedef struct {
    Object *spawner;
    Object *door;
    Object *lift;
    Volume *entry;
    Matrix *shot;
    Volume *exit;
} CutsceneSetup;

typedef struct {
    char pad00[0x45];
    unsigned char stage;
    char pad46[0x0E];
    CutsceneSetup *setup;
    char pad58[0x18];
    float timer;
} Cutscene;

extern Object D_002843D0;

extern int func_08C780(const Volume *volume, const Vec4 *point);
extern void func_0411A8(int value);
extern void func_1F8A18(Object *spawner);
extern void func_178460(Object *lift, unsigned char value);
extern Matrix *func_1AB6F8(float *horizontal, float *vertical, int slot, Cutscene *cutscene);
extern void func_001088(int system, void *update, Cutscene *data);
extern void func_08FE38(unsigned int mask);
extern void func_051010(Object *hero, Matrix *matrix);
extern void func_188B90(Object *door, int mode);
extern Matrix *func_003028(float *horizontal, float *vertical, int slot, int player);
extern void func_1F8C18(Object *spawner);
extern void func_0038E8(Vec4 *vector, int first, float value, int second);
extern void func_003718(int first, int second, float x, float y);
extern void func_027AA8(int index, unsigned char set, unsigned char clear);
extern void func_0845F8(Cutscene *cutscene, int notify);

static __inline__ Vec4 *GetPosition(Object *object)
{
    return &object->matrix.position;
}

void func_1AB4C8(Cutscene *cutscene)
{
    CutsceneSetup *setup = cutscene->setup;

    switch (cutscene->stage) {
    case 0: {
        Object *spawner = setup->spawner;
        Object *lift = setup->lift;

        if (func_08C780(setup->entry, GetPosition(&D_002843D0))) {
            func_0411A8(0);
            func_1F8A18(spawner);
            func_178460(lift, 0);
            func_001088(0, func_1AB6F8, cutscene);
            func_08FE38(0x200);
            cutscene->stage = 1;
            cutscene->timer = 90.0f;
        }
        break;
    }
    case 1:
        setup->spawner->setup->count = 0;
        cutscene->timer -= 1.0f;
        if (cutscene->timer <= 0.0f) {
            func_051010(&D_002843D0, setup->shot);
            if (setup->door->flags & 1)
                func_188B90(setup->door, 0);
            cutscene->stage = 2;
            cutscene->timer = 30.0f;
        }
        break;
    case 2:
        cutscene->timer -= 1.0f;
        if (cutscene->timer <= 0.0f) {
            Object *spawner;
            Matrix *shot;

            func_08FE38(2);
            shot = setup->shot;
            func_001088(0, func_003028, 0);
            func_0411A8(1);
            spawner = setup->spawner;
            func_1F8C18(spawner);
            spawner->setup->released = 1;
            func_0038E8(&shot->rows[2], 0, 1.0f, 3);
            func_003718(0, 3, 3.0f, 1.0f);
            cutscene->stage = 3;
        }
        break;
    case 3:
        if (func_08C780(setup->exit, GetPosition(&D_002843D0))) {
            func_027AA8(0x74, 1, 0xFF);
            func_0845F8(cutscene, 1);
        }
        break;
    }
}
