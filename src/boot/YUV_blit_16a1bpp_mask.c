/* RAC5 role
 * Symbol: YUV_blit_16a1bpp_mask
 * Name: YUV_blit_16a1bpp_mask
 * Kind: recovered
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts the marked blocks of a planar video frame to 16-bit
 *   pixels with one alpha bit. The mark bytes tell which blocks of 16 by 16
 *   pixels have changed.
 * Evidence: The boot symbol table names this address. It passes its twelve
 *   arguments and the format record rac5_yuv_desc_16a1bpp to func_01EABD20,
 *   which does the conversion. BinkCopyToBufferRect calls it for that surface
 *   type.
 * Scope: SCUS_976.15, BOOT 0x01EADFC8, one placement
 */

/* USA boot 0x01EADFC8, 68 bytes. */
typedef struct YuvPlane YuvPlane;
typedef struct YuvFormat YuvFormat;

extern const YuvFormat rac5_yuv_desc_16a1bpp;
extern void func_01EABD20(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                          const unsigned char *mask, int mask_pitch, const YuvPlane *planes, int src_x,
                          unsigned int src_y, unsigned int width, unsigned int height, unsigned int flags,
                          const YuvFormat *format);

void YUV_blit_16a1bpp_mask(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                           const unsigned char *mask, int mask_pitch, const YuvPlane *planes, int src_x,
                           unsigned int src_y, unsigned int width, unsigned int height, unsigned int flags)
{
    func_01EABD20(dest, dest_x, dest_y, pitch, mask, mask_pitch, planes, src_x, src_y, width, height, flags,
                  &rac5_yuv_desc_16a1bpp);
}
