/* Deregister the exception-frame table for this module. */
extern void *module_frame_table[];
extern void *__deregister_frame_info(void *begin);

void sn_dereg_frame(void)
{
    __deregister_frame_info(module_frame_table);
}
