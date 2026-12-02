/* Kalidon draw callback installed by the producer at 0x162958.
 * The pinned level link reproduces all 48 bytes. The dispatcher passes
 * a draw context and the registered payload, then ignores the result.
 * Revisit after review of the producer declaration and object replay.
 */
typedef struct DrawContext DrawContext;

typedef struct {
    char pad00[0x20];
    float axis[4];
    float position[4];
} Obj;

extern void func_162B90(Obj *object, float *axis, float *position,
                        int variant, float scale);

void func_162D80(DrawContext *context, void *payload)
{
    Obj *object = payload;

    func_162B90(object, object->axis, object->position, 1, 1.0f);
}
