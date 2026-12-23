/* RAC5 role
 * Symbol: func_1D0CE8
 * Name: DrawEffectBand
 * Kind: descriptive
 * Subsystem: Effects / Drawing
 * Confidence: medium
 * Behavior: Draws the textured band of an effect object. The low radius, the
 *   high radius, the height and the horizontal texture offset come from the
 *   object's state record; the vertical offset and the material override are
 *   zero.
 * Evidence: func_0792E8 builds and submits a textured band between two
 *   circles; the band record is D_0021DDF8. The function is reached only
 *   through a pointer, so the original name of the effect is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D0CE8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1D0CE8 */
typedef unsigned short u16;
typedef unsigned int u32;

struct Band {
    u16 repeat;
    u16 height;
    u16 low_color;
    u16 high_color;
    u32 segments;
    u32 material;
};

struct EffectState {
    float high_radius;
    float height;
    char pad08[0x0C];
    float low_radius;
    u16 u_offset;
};

struct EffectObject {
    char pad00[0x54];
    struct EffectState *state;
};

extern struct Band D_0021DDF8;
extern void func_0792E8(struct Band *band, void *transform, float low_radius, float high_radius,
                        float height, u16 u_offset, u16 v_offset, u32 material);

void func_1D0CE8(struct EffectObject *object)
{
    struct EffectState *state = object->state;

    func_0792E8(&D_0021DDF8, object, state->low_radius, state->high_radius, state->height,
                state->u_offset, 0, 0);
}
