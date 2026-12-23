/* RAC5 role
 * Symbol: func_035D10
 * Name: DrawSpriteAboveObject
 * Kind: descriptive
 * Subsystem: HUD / World sprites
 * Confidence: medium
 * Behavior: Projects the position of an object, raised by a given height,
 *   with the matrix of render context 0. When the depth is below 1.0 it does
 *   nothing. Otherwise it divides by the depth, adds the screen center of the
 *   context, sets the size of the given sprite slot with func_0BDB90 and
 *   queues the slot at the resulting screen position with func_0BDC78.
 * Evidence: func_0A13C8 is the DRAW_GetRenderContext; the body reads its
 *   first 64 bytes as a row-vector matrix and two floats at 0xC0 as a screen
 *   offset. func_0BDC78 is the routine that claims a table slot with a
 *   position and a kind byte. That the slot holds a sprite and the float at
 *   func_0BDB90 a size is inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x035D10; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x035D10 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object {
    char pad_00[0x30];
    Vec3 position;
} Object;

typedef struct RenderContext {
    float matrix[16];
    char pad_40[0x80];
    float center_x;
    float center_y;
} RenderContext;

extern RenderContext *func_0A13C8(int index, int flag);
extern void func_0BDB90(int sprite, float size);
extern void func_0BDC78(int sprite, int x, int y, int kind, unsigned int color, unsigned char flag);

void func_035D10(Object *object, int sprite, float size, float height)
{
    float center_x, center_y;
    float m0, m1, m3, m4, m5, m7, m8, m9, m11, m12, m13, m15;
    Vec3 *position;
    float x, y, z;
    float px, py, w;

    float scale;
    int screen_x, screen_y;

    center_x = func_0A13C8(0, 0)->center_x;
    center_y = func_0A13C8(0, 0)->center_y;
    func_0A13C8(0, 0);
    func_0A13C8(0, 0);
    func_0A13C8(0, 0);
    func_0A13C8(0, 0);

    func_0A13C8(0, 0);
    m0 = func_0A13C8(0, 0)->matrix[0];
    m1 = func_0A13C8(0, 0)->matrix[1];
    func_0A13C8(0, 0);
    m3 = func_0A13C8(0, 0)->matrix[3];
    m4 = func_0A13C8(0, 0)->matrix[4];
    m5 = func_0A13C8(0, 0)->matrix[5];
    func_0A13C8(0, 0);
    m7 = func_0A13C8(0, 0)->matrix[7];
    m8 = func_0A13C8(0, 0)->matrix[8];
    m9 = func_0A13C8(0, 0)->matrix[9];
    func_0A13C8(0, 0);
    m11 = func_0A13C8(0, 0)->matrix[11];
    m12 = func_0A13C8(0, 0)->matrix[12];
    m13 = func_0A13C8(0, 0)->matrix[13];
    func_0A13C8(0, 0);
    m15 = func_0A13C8(0, 0)->matrix[15];

    position = &object->position;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        x = position->x;
        y = position->y + height;
        z = position->z;
        px = x * m0 + y * m4 + z * m8 + m12;
        py = x * m1 + y * m5 + z * m9 + m13;
        w = x * m3 + y * m7 + z * m11 + m15;
        if (w < 1.0f) {
            return;
        }
        scale = 1.0f / w;
        screen_x = (int)(center_x + px * scale);
        screen_y = (int)(center_y + py * scale);
    } while (0);
    func_0BDB90(sprite, size);
    func_0BDC78(sprite, screen_x, screen_y, 1, 0xFFFFFFFFu, 3);
}
