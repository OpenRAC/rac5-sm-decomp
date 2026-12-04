/* Surface response with the motion pointer at 0x58. */
struct Motion;

struct Obj170518 {
    char pad00[0x30];
    float pos30[3];
    char pad3c[0x1C];
    struct Motion *motion;
};

#define SURFACE_OBJECT Obj170518
#include "surface_response.h" /* sha256: b5a76f326d629b2e739fc6cea9f10664ed852a3b0091314c3296915e70578a4d */

int func_170180(struct Obj170518 *o, float *hit, float *position, void *surface)
{
    return surface_response(o, hit, position, surface);
}
