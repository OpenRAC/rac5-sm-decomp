/* USA SCUS_976.15, 0x01E81230, 104-byte body.
 * Initializes four words at the render effect constructor priority and
 * snapshots the three control bytes.
 */
struct RenderEffectInitialWords {
    unsigned int word00;
    unsigned int word04;
    unsigned int word08;
    float value_0c;
};

extern struct RenderEffectInitialWords D_01F70AC8;
extern unsigned char re_src_a;
extern unsigned char re_src_b;
extern unsigned char re_src_c;
extern unsigned char re_dst_a;
extern unsigned char re_dst_b;
extern unsigned char re_dst_c;

void func_01E81230(int initialize, int priority)
{
    if (priority == 65535 && initialize) {
        D_01F70AC8.word00 = 0;
        D_01F70AC8.word04 = 0;
        D_01F70AC8.word08 = 0;
        D_01F70AC8.value_0c = 1.0f;
        re_dst_a = re_src_a;
        re_dst_b = re_src_b;
        re_dst_c = re_src_c;
    }
}
