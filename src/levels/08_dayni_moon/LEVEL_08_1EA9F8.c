#define REGISTER_UPDATE_CALLBACK func_088BB8
#define LEVEL_UPDATE_CALLBACK func_1EAA40
#define UPDATE_OBJECT func_21EE60
#include "registered_update.h" /* sha256: 006bf7814084a454729e55ffec2424a7d38fec8e3274e62d9e59b7271fd72ae9 */

void func_1EA9F8(void *object, float step)
{
    register_update(object, step);
}
