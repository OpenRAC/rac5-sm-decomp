/* RAC5 role
 * Symbol: func_10C3C0
 * Name: UpdatePathSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of the sprites on a curved path. It adds the
 *   step of the settings to the curve time of each sprite and stops it at 1.
 *   Once the byte behind the pointer at 0x38 of the path is zero, a sprite is
 *   marked as fading, and from then on its alpha falls by one ninth per call.
 *   Sprites at the end of the path or without alpha are removed, and the first
 *   index and count of the block are stored.
 * Evidence: No direct call exists: LEVEL_01:0x10F0A8 registers this address
 *   together with the vertex callback LEVEL_01:0x10E318 and a record size of
 *   28 bytes, and that callback uses the same fields of path and sprite. What
 *   owns the byte at the pointer is not known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x10D6A0
 */

/* LEVEL_10.REL:0x10D6A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float time;
    float radius;
    unsigned int color;
    float axis_y;
    float axis_x;
    float alpha;
    unsigned char fades;
} Sprite;

typedef struct {
    float step;
    float along;
    float aside;
} Settings;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Sprite *sprites;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    Block ring;
    char pad10[0x20];
    const Settings *settings;
    int f34;
    const unsigned char *active;
} Path;

void func_10C3C0(Path *path)
{
    const Settings *settings = path->settings;
    Block *block;

    for (block = path->ring.next; block != &path->ring; block = block->next) {
        Sprite *first = block->sprites + block->first;
        Sprite *end = first + block->count;
        Sprite *sprite = first;

        float full = 1.0f;
        float none = 0.0f;

        do {
            if (sprite->time >= full || sprite->alpha <= none) {
                if (sprite == first) {
                    first++;
                    sprite++;
                } else {
                    end--;
                    *sprite = *end;
                }
            } else {
                sprite->time += settings->step;
                if (sprite->time > 1.0f) {
                    sprite->time = 1.0f;
                }
                if (sprite->fades) {
                    sprite->alpha -= (0.1111111119389534f * STEP);
                    if (sprite->alpha < 0.0f) {
                        sprite->alpha = 0.0f;
                    }
                } else if (*path->active == 0) {
                    sprite->fades = 1;
                }
                sprite++;
            }
        } while (sprite != end);
        block->count = end - first;
        block->first = first - block->sprites;
    }
}
