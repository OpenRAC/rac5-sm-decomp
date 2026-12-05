typedef struct {
    unsigned char reserved_00[0x4c];
    float effect_position[3];
    unsigned char reserved_58[0x50];
    unsigned char pending;
    unsigned char position_sampled;
    unsigned char reserved_aa[3];
    unsigned char sample_position;
} ClankEffectState;

typedef struct {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0x12];
    ClankEffectState *effect;
} ClankEffectActor;

typedef struct {
    float position[3];
    float minimum_size;
    float maximum_size;
    float *preset;
} ClankEffectSpawn;

extern float D_0020F720[4];
extern int D_001F2A04;
extern float func_079528(void *actor);
extern int func_0798C0(char *actor);
extern float func_079A38(void *actor, float *matrix, int joint);
extern void func_079B18(void *actor, float *position, int joint);
extern void func_1B6208(ClankEffectActor *actor, float *position);
extern void func_0F8A40(int handle, ClankEffectSpawn *spawn, int count,
                        float spread, float scale);
