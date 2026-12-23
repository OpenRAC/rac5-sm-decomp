/* RAC5 role
 * Symbol: func_16B840
 * Name: UpdateZoneFromPathPoint
 * Kind: descriptive
 * Subsystem: Enemies / Path movement
 * Confidence: medium
 * Behavior: Keeps a table position of an actor in step with its path point.
 *   When the current path point is higher than the previous one it moves the
 *   position up while the next table entry does not exceed the point and stays
 *   inside the table; when it is lower it moves the position down while the
 *   entry at the position exceeds the point. With two equal values nothing
 *   changes.
 * Evidence: The accepted movement handlers call the function with the path
 *   point before and after a step. The table and its length come from the
 *   object linked at offset 0x14 of the control block, and the position is a
 *   byte of the same block. What an entry of the table stands for in the level
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16B840; one complete USA placement
 */

/* LEVEL_02.REL:0x16B840 */
typedef struct {
    char pad_00[0x29];
    unsigned char count;
} Settings;

typedef struct {
    char pad_000[0x6A8];
    unsigned char limits[1];
} OwnerData;

typedef struct {
    char pad_00[0x54];
    Settings *settings;
    OwnerData *data;
} Owner;

typedef struct {
    char pad_00[0x14];
    Owner *owner;
    char pad_18[0x43];
    unsigned char position;
} Link;

typedef struct {
    char pad_00[0x54];
    Link *link;
} Object;

void func_16B840(Object *object, unsigned char previous, unsigned char current)
{
    Link *link = object->link;
    unsigned char *limits = link->owner->data->limits;
    unsigned char count = link->owner->settings->count;
    unsigned char at;

    if (previous == current)
        return;

    if (previous < current) {
        at = link->position + 1;
        if (at >= count || limits[at] > current)
            return;
        link->position = at;
        for (;;) {
            at++;
            if (at >= count || limits[at] > current)
                return;
            link->position = at;
        }
    } else {
        at = link->position;
        if (at == 0 || limits[at] <= current)
            return;
        link->position = at - 1;
        for (;;) {
            at--;
            if (at == 0 || limits[at] <= current)
                return;
            link->position = at - 1;
        }
    }
}
