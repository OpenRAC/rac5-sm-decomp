/* Register the exception-frame table for this module. */
struct object;
extern void *module_frame_table[];
extern struct object module_frame_object;
extern void __register_frame_info_table(void *begin, struct object *record);

void sn_reg_frame(void)
{
    __register_frame_info_table(module_frame_table, &module_frame_object);
}
