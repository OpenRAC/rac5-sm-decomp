/* RAC5 role
 * Symbol: func_1580A0
 * Name: ActivateHookshot
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Caches the hookshot sound, converts the timer to seconds at 25 frames per
 *   second and rejects disabled slots with -1. Otherwise registers the hook and selects
 *   its color.
 * Evidence: The class table names Hookshot. REGISTER_HOOKSHOT uses the object position
 *   for both endpoints and the hot flag selects yellow or green.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x1593B0
 */
#define HOOKSHOT_SOUND D_001BDBF8
#define HOOKSHOT_LINK_BASE D_001B48A4
#define HOOKSHOT_OBJECT_POOL D_001DE3F8
#define GET_HOOKSHOT_SOUND func_106E98
#define HOOKSHOT_SLOT_DISABLED func_112A88
#define REGISTER_HOOKSHOT func_086158
#include "hookshot_activation_layout.h" /* sha256: 5d82beadcc1f4917cfb3d48971d0336c82d39d0e92715c011ffab20b7c0a77f4 */

int func_1580A0(Obj *o)
{
    Rec *rec = o->rec;
    Sub *sub = o->sub;

    if (HOOKSHOT_SOUND == 0) {
        HOOKSHOT_SOUND = GET_HOOKSHOT_SOUND(0x8de63d54u);
    }
    rec->timer = rec->timer * (1.0f / 25.0f);
    sub->f18 = rec->radius * rec->radius;
    if (Rebase(&rec->ref) && rec->ref.link->count <= rec->age) {
        rec->age = 0;
    }
    if (HOOKSHOT_SLOT_DISABLED(rec->restrict_slot[0], rec->restrict_slot[1], rec->restrict_slot[2]))
        return -1;
    sub->w10 = (int)o;
    sub->w14 = 0;
    sub->w00 = 0;
    sub->b0F = 0;
    sub->b0E = 5;
    REGISTER_HOOKSHOT(&HOOKSHOT_OBJECT_POOL, sub, o->pos, o->pos, 0x1410);
    o->b76 = 0x40;
    o->b77 = 0x80;
    o->b46 = 0;
    if (rec->hot != 0) {
        o->color = 0xFF00FFFF;
    } else {
        o->color = 0xFF00FF00;
    }
    return 1;
}
