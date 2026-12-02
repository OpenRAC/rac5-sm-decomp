/* USA LEVEL_16.REL:0x116958. Configures the camera for the selected player.
 * Pinned GNU EE -O2 -G0: 248 of 264 bytes, with 61 differing words from +0x00.
 * The source needs the original vector pointer lifetimes and a consistent
 * camera helper ABI before further frame and scheduling experiments.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj {
    unsigned char pad00[0x10];
    Vec3 basis;
    unsigned char pad1C[4];
    Vec3 direction;
    unsigned char pad2C[4];
    Vec3 position;
} Obj;

extern Obj *func_112CE8(int player);
extern void func_037D78(struct Obj *obj);
extern void func_003480(int priority, int mode, float distance, float blend);
extern void func_002D68(float rate, Vec3 *pos, int snap);
extern void func_0034B0(float *direction, int priority, int mode, float blend);
extern void func_0035C0(int priority, float blend, int mode);
extern void func_003590(int priority, float blend, int mode);
extern void func_003568(int priority, float blend, int mode);
extern void func_037D50(int snap);

void func_116958(int player)
{
    Obj *obj = func_112CE8(player);
    Vec3 target;
    const float blend = 1.0f;
    const float distance = 0.4f;

    func_037D78(obj);
    target.x = obj->position.x + obj->basis.x * distance;
    target.y = obj->position.y + obj->basis.y * distance;
    target.z = obj->position.z + obj->basis.z * distance;
    func_003480(1000, 3, distance, blend);
    func_002D68(0.0f, &target, 1);
    func_0034B0(&obj->direction.x, 1000, 3, blend);
    func_0035C0(1000, blend, 3);
    func_003590(1000, blend, 3);
    func_003568(1000, blend, 3);
    func_037D50(1);
}
