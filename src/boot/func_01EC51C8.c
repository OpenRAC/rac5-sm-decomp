/* RAC5 role
 * Symbol: func_01EC51C8
 * Name: StoreCheckedCardPages
 * Kind: descriptive
 * Subsystem: Memory card / Error correction
 * Confidence: high
 * Behavior: Joins the parts of a transfer in one buffer, then checks each
 *   page with its check bytes and copies the data to the read target through
 *   the cached and the uncached address. The target pointer moves on with
 *   every page. Returns 0 or the negative result of the check.
 * Evidence: The function at 0x01EC52F8, the request server of the card
 *   library, calls it with the request record. The body calls func_01EC5140
 *   for each page and memcpy; the page size, the byte count and the part sizes
 *   come from the record.
 * Scope: SCUS_976.15, BOOT 0x01EC51C8, one placement
 */

/* USA boot 0x01EC51C8, 300 bytes. */
typedef struct {
    int field_00;
    int result;
    int page_bytes;
    int bytes_left;
    int part_count;
    int part_bytes;
} CardPageRequest;

typedef struct {
    unsigned char bytes[256];
} PagePart;

extern PagePart D_01FDF604[];
extern unsigned char D_01FE0600[];
extern unsigned char *D_01FE1600;   /* the read target */
extern void *memcpy(void *, const void *, unsigned int);
extern int func_01EC5140(int bytes, unsigned char *data, const unsigned char *ecc);

int func_01EC51C8(CardPageRequest *request)
{
    unsigned char *page = D_01FE0600;
    int bytes_left;
    int size;
    int result;
    int i;

    for (i = 1; i < request->part_count; i++) {
        memcpy(page, &D_01FDF604[i], request->part_bytes);
        page += request->part_bytes;
    }
    page = D_01FE0600;
    bytes_left = request->bytes_left;
    while (bytes_left > 0) {
        result = func_01EC5140(request->page_bytes, page, page + request->page_bytes);
        if (result != 0)
            return result;
        size = request->page_bytes;
        if (bytes_left < size)
            size = bytes_left;
        memcpy(D_01FE1600, page, size);
        bytes_left -= size;
        memcpy((void *)((unsigned int)D_01FE1600 | 0x20000000), page, size);
        D_01FE1600 += size;
        page += request->page_bytes + request->page_bytes / 32;
    }
    return 0;
}
