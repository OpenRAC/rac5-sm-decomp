typedef struct {
    char pad00[8];
    float value;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Target;

typedef struct {
    char pad00[0x5A4];
    Target *target;
} Object;

extern void func_03BE20(void *obj);
extern float func_0013E8(void);
