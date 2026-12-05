typedef struct Object Object;

typedef struct {
    int index;
    char pad04[4];
    float transform[16];
} ShadowRow;

typedef struct {
    ShadowRow row[2];
} ShadowRows;

extern unsigned int D_00208AB8;
extern ShadowRow D_00208AC0[];
extern unsigned int D_00208B50;
extern ShadowRows D_00208B58;
extern ShadowRows D_00396F50;
extern float func_07CFB8(Object *, float *, int);
