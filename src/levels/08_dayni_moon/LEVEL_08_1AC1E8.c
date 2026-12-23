/* RAC5 role
 * Symbol: func_1AC1E8
 * Name: Level08Cutscene02Update
 * Kind: descriptive
 * Subsystem: Cutscenes / Level 8
 * Confidence: high
 * Behavior: Update of the third cutscene of level 8. Stage 0 waits until the
 *   hero enters a volume, then starts motion 3, shows two objects and gives
 *   the camera the stored view. Stage 1 waits for the end of the motion,
 *   starts motion 5 and changes five linked objects. Stage 2 waits for the end
 *   of motion 5, gives the camera back and removes the cutscene. While it
 *   runs, the stored view is also the listener matrix of the sound engine.
 * Evidence: The class table lists the body as the update slot of
 *   Level08Cutscene02. func_084AC8 and func_084C98 start motions and
 *   func_084A40 reports their end. D_00237F8E and D_0027EE78 are the switch
 *   and the matrix that LEVEL_08:0x01B710 passes to the sound engine's level
 *   update. What func_1F4728 does to the five objects is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AC1E8; one complete USA placement
 */

/* LEVEL_08.REL:0x1AC1E8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 rows[3];
    Vec4 position;
} Matrix;

typedef struct Volume Volume;
typedef struct CutsceneSetup CutsceneSetup;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char stage;
    char pad46[0x0E];
    CutsceneSetup *setup;
    char pad58[0xC];
    int flags;
} Object;

struct CutsceneSetup {
    Object *actors[5];
    Matrix *view;
    Volume *entry;
    Object *hidden;
};

extern Object D_002843D0;
extern unsigned char D_00237F8E;
extern Matrix D_0027EE78;

extern int func_08C780(const Volume *volume, const Vec4 *point);
extern void func_08FE38(unsigned int mask);
extern void func_084AC8(Object *object, float time, unsigned int motion);
extern void *func_001370(float *scale, float *angle, int system, void *data);
extern void func_0010F0(int system, void *(*update)(float *scale, float *angle, int system, void *data), Matrix *view);
extern int func_084A40(Object *object, int layer);
extern void func_084C98(Object *object, unsigned int motion, float blend, int a, int b, float start);
extern void func_1F4728(Object *object);
extern void func_001138(int system);
extern void func_0845F8(Object *object, int notify);

static __inline__ Vec4 *GetPosition(Object *object)
{
    return &object->matrix.position;
}

static __inline__ void SetListener(Matrix *listener)
{
    D_00237F8E = 1;
    D_0027EE78 = *listener;
}

void func_1AC1E8(Object *object)
{
    CutsceneSetup *setup = object->setup;
    unsigned int i;

    switch (object->stage) {
    case 0:
        if (func_08C780(setup->entry, GetPosition(&D_002843D0))) {
            func_08FE38(0x200);
            object->stage = 1;
            func_084AC8(object, 0.0f, 3);
            setup->hidden->flags &= ~0x800;
            object->flags &= ~0x20;
            func_0010F0(0, func_001370, setup->view);
            SetListener(setup->view);
        }
        break;
    case 1:
        if (func_084A40(object, 0)) {
            object->stage = 2;
            func_084C98(object, 5, 0.15f, 0, 1, 0.0f);
            for (i = 0; i < 5; i++)
                func_1F4728(setup->actors[i]);
        }
        SetListener(setup->view);
        break;
    case 2:
        SetListener(setup->view);
        if (func_084A40(object, 0)) {
            func_001138(0);
            func_08FE38(2);
            D_00237F8E = 0;
            func_0845F8(object, 1);
        }
        break;
    }
}
