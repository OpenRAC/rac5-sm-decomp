/* Surface response with the motion pointer at 0x54. */
struct Motion;

struct Obj19C590 {
    char pad00[0x30];
    float pos30[3];
    char pad3c[0x18];
    struct Motion *motion;
};

#define SURFACE_OBJECT Obj19C590
#include "surface_response.h" /* sha256: b5a76f326d629b2e739fc6cea9f10664ed852a3b0091314c3296915e70578a4d */

int func_19C1F8(struct Obj19C590 *o, float *hit, float *position, void *surface)
{
    return surface_response(o, hit, position, surface);
}
