#define REGISTER_UPDATE_CALLBACK func_07B328
#define LEVEL_UPDATE_CALLBACK func_1904E8
#define UPDATE_OBJECT func_1AD6B8
#include "registered_update.h" /* sha256: 006bf7814084a454729e55ffec2424a7d38fec8e3274e62d9e59b7271fd72ae9 */

void func_1904A0(void *object, float step)
{
    register_update(object, step);
}
