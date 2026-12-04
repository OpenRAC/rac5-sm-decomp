/*
 * USA SCUS_976.15, 0x01E9CC08..0x01E9CD0C.
 * Build six 128-bit clear-packet entries. The two coordinates of each
 * vertex are sign-extended after their four-bit subpixel scaling.
 * With sdk991111sync, the isolated SN link has 33 differing words
 * in 260 bytes, starting at +0x10. Revisit input-load scheduling and
 * the independent packet store order with the accepted draw-env control.
 */
typedef struct {
    unsigned long gif_tag;
    unsigned long gif_registers;
    unsigned long prim;
    unsigned long prim_address;
    unsigned long rgbaq;
    unsigned long rgbaq_address;
    unsigned long first_xyz;
    unsigned long first_xyz_address;
    unsigned long last_xyz;
    unsigned long last_xyz_address;
    unsigned long test;
    unsigned long test_address;
} GsClearPacket;

int sceGsSetDefClear(GsClearPacket *packet, short ztest, short x, short y,
                     short width, short height, unsigned char red,
                     unsigned char green, unsigned char blue,
                     unsigned char alpha, unsigned int z)
{
    unsigned long last_y = (unsigned long)((y + height) * 16);
    unsigned long first_y = (unsigned long)(y * 16);
    unsigned long last_x = (unsigned long)((x + width) * 16);
    unsigned long first_x = (unsigned long)(x * 16);
    unsigned long depth = (unsigned long)z << 32;
    unsigned long color = (unsigned long)red
                        | ((unsigned long)green << 8)
                        | ((unsigned long)blue << 16)
                        | ((unsigned long)alpha << 24)
                        | 0x3f80000000000000UL;

    packet->gif_tag = 0x30000;
    packet->gif_registers = 0x47;
    packet->prim_address = 0;
    packet->prim = 6;
    packet->rgbaq_address = 1;
    packet->rgbaq = color;
    packet->first_xyz_address = 5;
    packet->first_xyz = first_x | (first_y << 16) | depth;
    packet->last_xyz_address = 5;
    packet->last_xyz = last_x | (last_y << 16) | depth;
    packet->test_address = 0x47;
    if (ztest != 0)
        packet->test = ((unsigned long)(ztest & 3) << 17) | 0x10000;
    else
        packet->test = 0x30000;

    __builtin_rac5_sync();
    return 6;
}
