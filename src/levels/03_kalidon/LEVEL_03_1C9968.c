#define REGISTER_UPDATE_CALLBACK func_080A28
#define LEVEL_UPDATE_CALLBACK func_1C99B0
#define UPDATE_OBJECT func_1F0C38
#include "registered_update.h" /* sha256: 006bf7814084a454729e55ffec2424a7d38fec8e3274e62d9e59b7271fd72ae9 */

void func_1C9968(void *object, float step)
{
    register_update(object, step);
}
