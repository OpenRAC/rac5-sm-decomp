/* RAC5 role
 * Symbol: YUV_blit_32abpp
 * Name: YUV_blit_32abpp
 * Kind: recovered
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts a rectangle of a planar video frame to 32-bit pixels
 *   with alpha.
 * Evidence: The boot symbol table names this address. It passes its ten
 *   arguments and the format record rac5_yuv_desc_32abpp to func_01EAB7E0,
 *   which does the conversion. BinkCopyToBufferRect calls it for that surface
 *   type.
 * Scope: SCUS_976.15, BOOT 0x01EADF90, one placement
 */

/* USA boot 0x01EADF90, 52 bytes. */
typedef struct YuvPlane YuvPlane;
typedef struct YuvFormat YuvFormat;

extern const YuvFormat rac5_yuv_desc_32abpp;
extern void func_01EAB7E0(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                          const YuvPlane *planes, unsigned int src_x, unsigned int src_y, unsigned int width,
                          unsigned int height, unsigned int flags, const YuvFormat *format);

void YUV_blit_32abpp(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch, const YuvPlane *planes,
                     unsigned int src_x, unsigned int src_y, unsigned int width, unsigned int height,
                     unsigned int flags)
{
    func_01EAB7E0(dest, dest_x, dest_y, pitch, planes, src_x, src_y, width, height, flags, &rac5_yuv_desc_32abpp);
}
