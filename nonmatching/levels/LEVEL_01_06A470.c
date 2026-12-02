/* USA LEVEL_01 [0x06A470, 0x06A764).
 *
 * GNU EE trial links 752 of 756 bytes. The first difference at +0x48 is
 * the epilogue branch displacement. Revisit the source lifetime of the
 * orientation pointer at the first transform and the draw-call schedule.
 */
typedef struct {
    float v[3];
} Vec3;

typedef struct {
    float m[3][4];
} Matrix;

typedef struct {
    char unknown_00[4];
    unsigned int flags;
} RenderLink;

typedef struct {
    char unknown_00[0x48];
    RenderLink *link;
} RenderObject;

typedef struct {
    char unknown_00[0x5A4];
    RenderObject *primary;
    RenderObject *secondary;
    char unknown_5AC[0x3B4];
    unsigned long long render_flags;
    char unknown_968[0x470];
    Matrix orientation;
    char unknown_E08[0x100];
    float field_of_view;
    char unknown_F0C[4];
    unsigned long long flags;
} Actor;

extern Vec3 D_0020EE80;
extern Vec3 D_0020EE90;
extern int D_001F63E0;

extern unsigned short func_03A360(char *);
extern void func_03BE20(void *);
extern void func_125D40(Vec3 *, Matrix *, Vec3 *);
extern float func_0013D8(void);
extern float func_0011F0(void);
extern float func_001200(void);
extern void func_001410(float);
extern void func_001210(float, float);
extern void func_001228(void);
extern void func_07C030(void);
extern void func_0A0908(int);
extern void func_0A0928(unsigned int);
extern void func_0A0BC0(int);
extern void func_0A0BA0(int, unsigned int, unsigned int);
extern void func_0A2468(int);
extern void func_0A2110(int, unsigned int);
extern void func_06A180(RenderObject *, Vec3 *, unsigned short, float);

void func_06A470(int pass, Actor *actor)
{
    unsigned short id = func_03A360((char *)actor);
    RenderObject *primary = actor->primary;
    RenderObject *secondary = actor->secondary;
    const unsigned long long special = 0x80000000000ULL;
    Vec3 main_offset;
    Vec3 secondary_offset;
    Matrix *orientation;
    float saved_fov;
    float saved_near;
    float saved_far;

    if (primary == 0 || !((unsigned char)(actor->flags >> 2) & 1)
        || (primary->link->flags & 0x80))
        return;

    func_03BE20(actor);
    orientation = &actor->orientation;
    func_125D40(&main_offset, orientation, &D_0020EE80);
    saved_fov = func_0013D8();
    saved_near = func_0011F0();
    saved_far = func_001200();
    func_001410(actor->field_of_view);
    if (!(actor->render_flags & special))
        func_001210(0.05f, 10.0f);

    func_001228();
    func_07C030();
    func_0A0908(1);
    func_0A0BC0(0);
    func_0A0BA0(0, 0xFFFFFFFFU, 0xFFFFFFFFU);
    func_0A2468(1);
    if (actor->render_flags & special) {
        func_0A2110(1, 2);
    } else {
        D_001F63E0 = 1;
        func_0A2110(1, 1);
    }
    func_0A0928(9);
    func_06A180(primary, &main_offset, id, 1.0f);
    if (secondary != 0 && ((unsigned char)(actor->flags >> 2) & 1)
        && !(secondary->link->flags & 0x80)) {
        func_125D40(&secondary_offset, orientation, &D_0020EE90);
        func_06A180(secondary, &secondary_offset, id, 1.0f);
    }

    func_0A0BA0(1, 0xFFFFFFFFU, 0xFFFFFFFFU);
    func_0A2110(1, 2);
    func_0A0908(9);
    D_001F63E0 = 7;
    func_06A180(primary, &main_offset, id, 1.0f);
    if (secondary != 0 && ((unsigned char)(actor->flags >> 2) & 1)
        && !(secondary->link->flags & 0x80)) {
        func_125D40(&secondary_offset, orientation, &D_0020EE90);
        func_06A180(secondary, &secondary_offset, id, 1.0f);
    }

    func_001410(saved_fov);
    func_001210(saved_near, saved_far);
    func_001228();
    func_07C030();
}
