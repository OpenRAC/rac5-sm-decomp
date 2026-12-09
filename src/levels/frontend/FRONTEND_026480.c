/* USA FRONTEND.REL copy of the accepted boot source src/boot/__deregister_frame_info.c (boot 0x01E99310),
   placed at 0x026480..+120. Calls and data use this module's local addresses;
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

extern frame_info *D_001EF340;
extern void free(void *p);
extern void abort(void) __attribute__((noreturn));

void *__deregister_frame_info(void *begin) {
    frame_info **p;
    frame_info *ob;

    for (p = &D_001EF340; *p != 0; p = &(*p)->next) {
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
