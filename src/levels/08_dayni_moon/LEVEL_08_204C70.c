#include "child_update_layout.h" /* sha256: e2cf508a9824ff490f004767757b37011fb6530ad40352b08c780b28221a1f38 */

extern void func_084C98(void *object, int effect, int a, int b, float fade, float delay);
extern void func_036D98(char *object);
extern void func_037100(char *object, int index);

#define UPDATE_EFFECT func_084C98
#define UPDATE_PREPARE func_036D98
#define UPDATE_SELECT func_037100

void func_204C70(Obj *object)
{
#include "child_update_body.h" /* sha256: f6dc65ca501a3b9bf4703dd70a6e77794685297d8bea8841ef61cfeeca7d9db8 */
}
