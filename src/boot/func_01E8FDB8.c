/*
 * USA boot SCUS_976.15 func_01E8FDB8 at 0x01E8FDB8.
 * Pinned compiler and GNU assembler. The isolated SN link reproduces
 * all 60 body bytes.
 * Called by the CORE_higPs2Heap static initializer. Priority 65535 and a
 * nonzero initialization argument enable a KiB-aligned heap size from the two
 * linker boundaries.
 */

extern unsigned char _jmsheap_start[];
extern unsigned char _jmsheap_end[];
extern unsigned int HIGPS2_HEAP_SIZE;

void func_01E8FDB8(int initialize, int priority)
{
    if (priority == 65535 && initialize != 0) {
        int size = (int)_jmsheap_end - (int)_jmsheap_start;
        HIGPS2_HEAP_SIZE = size & -1024;
    }
}
