/* RAC5 role
 * Symbol: __register_frame_info_table
 * Name: __register_frame_info_table
 * Kind: descriptive
 * Subsystem: Runtime / Exception tables
 * Confidence: high
 * Behavior: Fills a caller-supplied record for a table of frame
 *   descriptions, with the table as first entry and array and with no range
 *   and no count yet, and puts it at the head of the list of registered
 *   records.
 * Evidence: The body is the function of the same name in the public GCC
 *   runtime source frame.c and in the boot program
 *   (src/boot/__register_frame_info_table.c). Its only caller in each module
 *   is the tail call of sn_reg_frame, and the accepted __deregister_frame_info
 *   beside it walks the same list D_002F5590.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1423C8, LEVEL_21.REL + 0x1423C8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1423C8 */
struct object {
    void *pc_begin;
    void *pc_end;
    void *fde_begin;
    void *fde_array;
    unsigned int count;
    struct object *next;
};

extern struct object *D_002F5590;

void __register_frame_info_table(void *begin, struct object *ob)
{
    ob->fde_begin = begin;
    ob->fde_array = begin;
    ob->pc_begin = ob->pc_end = 0;
    ob->count = 0;
    ob->next = D_002F5590;
    D_002F5590 = ob;
}
