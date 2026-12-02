/* USA LEVEL_04 0x032A98 and LEVEL_08 0x035D10, pinned / gnu-ee-trial, -O2 -G0.
 * Both link to 692/704 bytes, first difference +0x10.
 * Recover the projection temporary lifetimes and measured per-module bindings. */

typedef struct {
    char pad00[0x30];
    float position[3];
} Actor;

typedef struct {
    float transform[16];
    char pad40[0x80];
    float center_x;
    float center_y;
} Camera;

extern Camera *func_09C430(int camera, int view);
extern void func_0B84A8(int index, float value);
extern void func_0B8590(int index, int x, int y, int kind, int unused, unsigned char flags);

void func_032A98(Actor *actor, int index, float value, float height)
{
    float center_x = func_09C430(0, 0)->center_x;
    float center_y = func_09C430(0, 0)->center_y;
    float m0, m1, m3, m4, m5, m7, m8, m9, m11, m12, m13, m15;
    float x, y, z, w, scale;
    int screen_x, screen_y;

    func_09C430(0, 0);
    func_09C430(0, 0);
    func_09C430(0, 0);
    func_09C430(0, 0);
    func_09C430(0, 0);
    m0 = func_09C430(0, 0)->transform[0];
    m1 = func_09C430(0, 0)->transform[1];
    func_09C430(0, 0);
    m3 = func_09C430(0, 0)->transform[3];
    m4 = func_09C430(0, 0)->transform[4];
    m5 = func_09C430(0, 0)->transform[5];
    func_09C430(0, 0);
    m7 = func_09C430(0, 0)->transform[7];
    m8 = func_09C430(0, 0)->transform[8];
    m9 = func_09C430(0, 0)->transform[9];
    func_09C430(0, 0);
    m11 = func_09C430(0, 0)->transform[11];
    m12 = func_09C430(0, 0)->transform[12];
    m13 = func_09C430(0, 0)->transform[13];
    func_09C430(0, 0);
    m15 = func_09C430(0, 0)->transform[15];

    x = actor->position[0];
    y = actor->position[1] + height;
    z = actor->position[2];
    w = x * m3 + y * m7 + z * m11 + m15;
    if (!(w < 1.0f)) {
        scale = 1.0f / w;
        screen_y = (int)(center_y + (x * m1 + y * m5 + z * m9 + m13) * scale);
        screen_x = (int)(center_x + (x * m0 + y * m4 + z * m8 + m12) * scale);
        func_0B84A8(index, value);
        func_0B8590(index, screen_x, screen_y, 1, -1, 3);
    }
}
