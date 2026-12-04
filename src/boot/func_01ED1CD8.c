/* SCUS_976.15 at 0x01ED1CD8. The pinned compiler and GNU assembler
 * reproduce all 36 body bytes in an isolated SN link. Integration requires
 * binding the sceTtyInit call to this definition and reviewing its declaration.
 */

struct TtyRing {
    int capacity;
    unsigned int count;
    unsigned char *read_position;
    unsigned char *write_position;
    unsigned char bytes[0x100];
};

extern struct TtyRing D_01FE3980;

struct TtyRing *func_01ED1CD8(int capacity)
{
    D_01FE3980.capacity = capacity;
    D_01FE3980.count = 0;
    D_01FE3980.write_position = D_01FE3980.bytes;
    D_01FE3980.read_position = D_01FE3980.bytes;
    return &D_01FE3980;
}
