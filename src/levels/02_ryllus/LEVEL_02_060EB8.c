/* RAC5 role
 * Symbol: func_060EB8
 * Name: UpdateSpriteFollowingPlayer
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: medium
 * Behavior: Per-frame update of a drifting sprite that follows the player.
 *   It sets the horizontal position (x and z) of the sprite to the position of
 *   the player plus the offset kept in the sprite, leaves the height alone and
 *   then runs the shared sprite update.
 * Evidence: func_0EB8D0 is the relay of the drifting sprite update that
 *   ages, fades and moves the sprite. D_0024C650 is the player record, whose
 *   position lies at offset 0x30. Which effect installs this callback was not
 *   checked.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x060EB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x060EB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x34];
    float offset_x;
    float offset_z;
} Motion;

typedef struct {
    char pad_00[0xC];
    Vec3 position;
    char pad_18[0xC];
    Motion motion;
} Sprite;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Player;

extern Player D_0024C650;

extern void func_0EB8D0(Sprite *sprite);

void func_060EB8(Sprite *sprite)
{
    Motion *motion = &sprite->motion;

    sprite->position.x = D_0024C650.position.x + motion->offset_x;
    sprite->position.z = D_0024C650.position.z + motion->offset_z;
    func_0EB8D0(sprite);
}
