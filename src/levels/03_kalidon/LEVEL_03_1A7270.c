/* RAC5 role
 * Symbol: func_1A7270
 * Name: SetupMushroomCloud
 * Kind: descriptive
 * Subsystem: Moby classes / MushroomCloud
 * Confidence: high
 * Behavior: Level setup of the mushroom cloud. It writes two texture numbers
 *   into two particle keys, registers a particle group for each key with the
 *   same draw and update routines and a record size of 72 bytes, and stores
 *   the two group handles. It then looks up a sound and, when it exists, sets
 *   its two distances to 12 and 50.
 * Evidence: No direct call exists; the class table names this slot
 *   MushroomCloud::level_setup, and the accepted LEVEL_16:0x15E168 is the same
 *   function in the multiplayer levels. func_096578 fills a particle key,
 *   func_096750 returns the group for it, func_1282D0 finds a sound by its
 *   signature and func_1A7398 is the accepted update of the particles. That
 *   the floats at 0x18 and 0x1C of the sound are its near and far distance is
 *   inferred from their use elsewhere.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A7270; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1A7270 */
struct Block;
struct Link;
struct RenderContext;

typedef struct {
    char pad00[0x18];
    float near_distance;
    float far_distance;
} Sound;

extern int D_002B2C40[];
extern unsigned int D_0022174C;
extern unsigned int D_00221750;
extern struct { Sound *value; } D_00221754;
extern int D_003B2068;
extern int D_003B206C;

extern int func_1A76D0(void *packet, int capacity, struct Link *link, const struct RenderContext *context);
extern void func_1A7398(struct Block *head);
extern void func_096578(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_096750(const void *key_data);
extern Sound *func_1282D0(unsigned int signature);

void func_1A7270(void)
{
    unsigned int first[4];
    unsigned int second[4];

    D_0022174C = (D_0022174C & 0xF800FFFF) | (D_002B2C40[4] << 16);
    D_00221750 = (D_00221750 & 0xF800FFFF) | (D_002B2C40[1] << 16);
    func_096578(first, D_0022174C, (unsigned int)func_1A76D0, 0x48, 0, -1, (unsigned int)func_1A7398);
    func_096578(second, D_00221750, (unsigned int)func_1A76D0, 0x48, 0, -1, (unsigned int)func_1A7398);
    D_003B2068 = func_096750(first);
    D_003B206C = func_096750(second);
    D_00221754.value = func_1282D0(0x6F4AE907);
    if (D_00221754.value != 0) {
        D_00221754.value->near_distance = 12.0f;
        D_00221754.value->far_distance = 50.0f;
    }
}
