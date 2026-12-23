/* RAC5 role
 * Symbol: __deregister_frame_info
 * Name: __deregister_frame_info
 * Kind: recovered
 * Subsystem: C++ runtime / Exception tables
 * Confidence: high
 * Behavior: Takes the record of an exception frame table out of the list
 *   D_002F5590. The record is found by the start address of its table; its
 *   sorted copy is freed when there is one, and the record is returned. When
 *   no record has this address the program is aborted.
 * Evidence: The code is __deregister_frame_info of the public GCC 2.95
 *   runtime, and the boot holds the same function with its symbol. The small
 *   function at LEVEL_15:0x143DF4 calls it with the frame table of the module.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1423F0, LEVEL_21.REL + 0x1423F0; 21
 *   complete USA placements share this behavior
 */

/* USA LEVEL_15.REL copy of the accepted boot source src/boot/__deregister_frame_info.c (boot 0x01E99310),
   placed at 0x1423F0..+120. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
/* __deregister_frame_info -- unlinks and returns the registered frame-info record starting at the given address. */
typedef struct frame_info {
    void *buffer_owner;
    int pad4;
    void *begin;
    void *buffer;
    int pad10;
    struct frame_info *next;
} frame_info;

extern frame_info *D_002F5590;
extern void free(void *p);
extern void abort(void) __attribute__((noreturn));

void *__deregister_frame_info(void *begin) {
    frame_info **p;
    frame_info *ob;

    for (p = &D_002F5590; *p != 0; p = &(*p)->next) {
        ob = *p;
        if (ob->begin == begin) {
            *p = ob->next;
            if (ob->buffer_owner != 0) {
                free(ob->buffer);
            }
            return ob;
        }
    }
    abort();
}
