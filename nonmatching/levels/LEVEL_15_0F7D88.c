/* USA LEVEL_15.REL and LEVEL_21.REL at 0x0F7D88.
 * Linked with pinned, 832 of 804 bytes.
 * 147 differing words by offset, first difference at +0x0.
 * Recover the callback registration types and the scalar lifetimes around the
 * direction vector.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x4403C];
    unsigned char pending_reset;
    char pad4403D[0xF];
    float fade_frame;
    char pad44050[0x20];
    float camera_scale;
} GameState;

extern GameState D_002A8B58;
extern unsigned char D_00144074;
extern Vec3 D_002F3DEC;
extern Vec3 D_002ECBB8;
extern Vec3 D_002F3DB0;

extern void func_0F7D60(void);
extern void func_0F7D58(void);
extern void func_06C9B8(int);
extern void func_0866F8(int, unsigned int, unsigned char, unsigned char);
extern void func_0219D0(float);
extern void func_065748(int, int);
extern int func_0656A8(unsigned int, unsigned int, unsigned int);
extern int func_0656F8(void *, void (*)(void *), unsigned int);
extern void func_07E638(int, void (*)(void), void *, int);
extern void func_0F79D0(void);
extern void func_0F7A20(void);
extern void func_0F7A48(void);
extern void func_0F7A68(void);
extern void func_0F7A70(void);
extern void func_0F78D8(void);
extern void func_0F7980(void);
extern void func_13B120(void);
extern void func_132678(void);
extern void func_0F6590(void);
extern void func_132718(void);
extern void func_132758(void);
extern void func_13D0C8(Vec3 *);
extern void func_0F63A8(void);
extern void func_0F76F8(void);
extern void func_0FA710(void);
extern void func_137368(void);
extern void func_125E88(void);
extern void func_127540(void);
extern void func_0F73D0(void);
extern void func_12B1F8(void);
extern void func_011BF0(float);
extern void func_0F5360(void);
extern float sqrtf(float);

void func_0F7D88(void *scene)
{
    float previous;
    float frame;
    float brightness;
    float alpha;
    float scale;
    float distance;
    Vec3 direction;
    Vec3 offset;

    D_00144074 = 0;
    if (D_002A8B58.pending_reset) {
        func_0F7D60();
        D_002A8B58.pending_reset = 0;
    }
    func_0F7D58();
    func_06C9B8(0);
    previous = D_002A8B58.fade_frame;
    frame = previous + 1.0f;
    if (frame < 10.0f) {
        func_0866F8(0, 0xFF000000U, 0x20, 3);
        brightness = 0.0f;
    } else if (frame < 15.0f) {
        alpha = 1.0f - (frame - 10.0f) * 0.2f;
        func_0866F8(0, (unsigned int)(int)(alpha * 255.9f) << 24, 0x20, 3);
        brightness = 1.0f - alpha;
    } else if (previous < 15.0f) {
        func_0866F8(0, 0xFFFFFF, 0x20, 3);
        brightness = 1.0f;
    } else {
        goto register_callbacks;
    }
    func_0219D0(brightness);
    D_002A8B58.fade_frame = frame;

register_callbacks:
    func_065748((int)scene, (int)func_0F79D0);
    func_0656A8((unsigned int)scene, (unsigned int)func_0F7A20, 0);
    func_07E638(7, func_0F7A48, scene, 0);
    func_0656F8(scene, (void (*)(void *))func_0F7A68, 0);
    func_0656F8(scene, (void (*)(void *))func_0F7A70, 1);
    func_07E638(0x1D, func_0F78D8, 0, 0);
    func_0F7980();
    func_13B120();
    func_132678();
    func_0F6590();
    func_132718();
    func_132758();

    direction = D_002F3DEC;
    scale = D_002A8B58.camera_scale * 4.0f + 1.0f;
    D_002ECBB8.x = direction.x;
    D_002ECBB8.z = direction.z;
    D_002ECBB8.y = direction.y;
    distance = scale * -sqrtf(direction.x * direction.x + direction.y * direction.y +
                              direction.z * direction.z);
    offset.x = distance * D_002F3DB0.x;
    offset.y = distance * D_002F3DB0.y;
    offset.z = distance * D_002F3DB0.z;
    func_13D0C8(&offset);
    func_0F63A8();
    func_0F76F8();
    func_0FA710();
    func_137368();
    func_125E88();
    func_127540();
    func_0F73D0();
    func_12B1F8();
    func_011BF0(0.25f);
    func_0F5360();
}
