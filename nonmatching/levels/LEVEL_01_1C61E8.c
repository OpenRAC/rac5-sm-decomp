/* USA LEVEL_01.REL [0x1C61E8, 0x1C6480), vendor update.
 * Pinned GNU EE -O2 -G0 links 640 of 664 bytes in Pokitaru, with
 * 164 differing words from the entry. Reopen with evidence for the
 * original distance temporaries and the shared dialogue-state binding. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int state;
    char pad_04[4];
    unsigned char alternate;
} VendorState;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x18];
    VendorState *vendor;
    char pad_58[0xC];
    unsigned int flags;
} Object;

extern Object D_00235140;
extern unsigned char D_00208F74;

extern char *func_0011D8(void);
extern int func_07CAB8(char *, int);
extern void func_07CB58(Object *, float, unsigned int);
extern void func_0B5400(void *);
extern char *func_1324B0(int);
extern void func_0B54A8(void *, void *, void *, void *);
extern int func_087F88(int);
extern int func_06AB80(char *);
extern void func_06AA40(char *, int);
extern void func_0CF190(unsigned char);
extern int func_0BC400(int, int);
extern void func_07CD28(Object *, unsigned int, float, int, int, float);

static __inline__ float squared_distance(const Vec3 *a, const Vec3 *b)
{
    Vec3 delta;

    delta.x = a->x - b->x;
    delta.y = a->y - b->y;
    delta.z = a->z - b->z;
    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}

void func_1C61E8(Object *object)
{
    float main_distance = squared_distance(&D_00235140.position, &object->position);
    VendorState *vendor = object->vendor;
    Object *other = (Object *)func_0011D8();
    float other_distance = 0.0f;

    if (other != 0)
        other_distance = squared_distance(&other->position, &object->position);

    if (main_distance <= 64.0f && other_distance >= 9.0f) {
        if (func_07CAB8((char *)object, 0)) {
            if (vendor->state == 1) {
                func_07CB58(object, 0.0f, 0);
                vendor->state = 0;
                D_00208F74 = 1;
            } else if (vendor->state == 0) {
                func_07CB58(object, 0.0f, 2);
                vendor->state = 2;
            }
        }
        if (main_distance <= 6.25f) {
            if (D_00208F74 != 0) {
                func_0B5400(0);
                D_00208F74 = 0;
            }
            func_0B54A8(0, func_1324B0(502), 0, 0);
            if (func_087F88(2) & 0x1000) {
                if (func_06AB80((char *)&D_00235140))
                    func_06AA40((char *)&D_00235140, 0);
                func_0CF190(vendor->alternate != 0);
                func_0BC400(9, 0);
            }
        }
    } else if (vendor->state == 0 || vendor->state == 2) {
        object->flags &= ~0x800U;
        if (vendor->state == 0)
            func_07CB58(object, 0.0f, 1);
        else
            func_07CD28(object, 1, 0.2f, 0, 1, 0.0f);
        vendor->state = 1;
    }
}
