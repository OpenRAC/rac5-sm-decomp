/* USA LEVEL_01 0x19FA20, 420 bytes. GNU EE divpad-blockmove reproduces the
 * reference placement. The seven other placements need verified local targets,
 * including data references to the transform eight bytes into each row.
 * With reference addresses, their first differing word is at +0x04. */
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

void func_19FA20(Object *object)
{
    unsigned int i;

    for (i = 0; i < D_00208AB8; ++i) {
        func_07CFB8(object, D_00208AC0[i].transform, D_00208AC0[i].index);
    }
    D_00396F50 = D_00208B58;
    for (i = 0; i < D_00208B50; ++i) {
        func_07CFB8(object, D_00208B58.row[i].transform, D_00208B58.row[i].index);
    }
}
