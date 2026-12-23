/* RAC5 role
 * Symbol: func_165740
 * Name: UpdateTrailSpriteChains
 * Kind: descriptive
 * Subsystem: Rendering / Sprite chains
 * Confidence: high
 * Behavior: Update callback of a particle group. It lowers the time of every
 *   trail particle by the rate of its settings. A particle is replaced by the
 *   last one of its page when its time is over or when one of two flag bits of
 *   its source object is set. The count of the page is stored again.
 * Evidence: The accepted LEVEL_16:0x165CF0 registers this address with the
 *   draw callback at 0x165828 for records of 24 bytes; no direct call exists.
 *   The tested bits are 1 and 2 of the flag word at 0x64 of the source object;
 *   other accepted functions test the same word before they use an object.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x165740; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x165740 */
typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} Source;

typedef struct {
    char pad_00[0x20];
    float rate;
} Trail;

typedef struct {
    float elapsed;
    float dx, dy, dz;
    Source *source;
    Trail *trail;
} Particle;

typedef struct Page {
    struct Page *prev;
    struct Page *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Page;

void func_165740(Page *head)
{
    Page *page;

    for (page = head->next; page != head; page = page->next) {
        Particle *particle = page->particles + page->start;
        Particle *end = particle + page->count;

        do {
            Trail *trail = particle->trail;

            if (particle->elapsed <= 0.0f || ((particle->source->flags >> 1) & 3) != 0) {
                *particle = *--end;
            } else {
                particle->elapsed -= trail->rate;
                particle++;
            }
        } while (particle != end);
        page->count = end - (page->particles + page->start);
    }
}
