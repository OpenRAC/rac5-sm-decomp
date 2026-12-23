/* RAC5 role
 * Symbol: func_061728
 * Name: UpdateSpriteFollowingPlayer
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: medium
 * Behavior: Per-frame update of a drifting sprite that follows the player.
 *   It sets the horizontal position (x and z) of the sprite to the position of
 *   the player plus the offset kept in the sprite, leaves the height alone and
 *   then runs the shared sprite update.
 * Evidence: func_0EFF10 is the relay of the drifting sprite update that
 *   ages, fades and moves the sprite. D_002843D0 is the player record, whose
 *   position lies at offset 0x30. Which effect installs this callback was not
 *   checked.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x061728; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x061728 */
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

extern Player D_002843D0;

extern void func_0EFF10(Sprite *sprite);

void func_061728(Sprite *sprite)
{
    Motion *motion = &sprite->motion;

    sprite->position.x = D_002843D0.position.x + motion->offset_x;
    sprite->position.z = D_002843D0.position.z + motion->offset_z;
    func_0EFF10(sprite);
}
