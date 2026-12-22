/* RAC5 role
 * Symbol: func_0E2CB8
 * Name: SpawnSurfaceParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Builds the key of a particle emitter from a kind, an index and a
 *   flag, sets the lowest bit of its flag byte and looks the emitter up. When
 *   one exists, it emits one particle at the position with the given
 *   direction, start and end size, durations and color.
 * Evidence: func_0E2980 fills the key, func_08F8B0 returns the emitter
 *   number or -1, and func_0E2A40 is the function that places one particle on
 *   a surface that faces up. The meaning of the index is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0E2CB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0E2CB8 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    char pad00[0x0A];
    unsigned char flags;
    char pad0B[5];
} Request;

extern void func_0E2980(Request *req, int kind, int index, unsigned int flag);
extern int func_08F8B0(Request *req);
extern void func_0E2A40(int emitter, V3 *pos, V3 *dir, float start, float end, unsigned int life, unsigned int grow, unsigned int fade, unsigned int color);

void func_0E2CB8(int kind, V3 *pos, V3 *dir, float start, float end, unsigned int life, unsigned int grow, unsigned int fade,
                 unsigned int color, unsigned int flag, int index)
{
    Request req;
    int emitter;

    func_0E2980(&req, kind, index, flag);
    req.flags |= 1;
    emitter = func_08F8B0(&req);
    if (emitter != -1) {
        func_0E2A40(emitter, pos, dir, start, end, life, grow, fade, color);
    }
}
