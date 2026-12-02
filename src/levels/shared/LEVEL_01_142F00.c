/*
 * 76 of 76 bytes at all nine checked sites. Pokitaru is exact. The other eight sites differ in one local call word at +0x38.
 * Reopen with reviewed strict local bindings for the effect helper.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct CallbackContext CallbackContext;

typedef struct {
    unsigned char reserved_00[0x30];
    Vec3 position;
    unsigned char reserved_3c[0x1c];
    int effect;
} Actor;

extern void func_0EAB50(int effect, int index, Vec3 *position, int options,
                        float first, float second, float third, float scale);

void func_142F00(CallbackContext *context, Actor *actor)
{
    func_0EAB50(actor->effect, 0, &actor->position, 0, 0.75f, 2.5f, 1.0f, 0.45000002f);
}
