#define REGISTER_UPDATE_CALLBACK func_07E2E8
#define LEVEL_UPDATE_CALLBACK func_1B1520
#define UPDATE_OBJECT func_1CB260
#include "registered_update.h" /* sha256: 006bf7814084a454729e55ffec2424a7d38fec8e3274e62d9e59b7271fd72ae9 */

void func_1B14D8(void *object, float step)
{
    register_update(object, step);
}
