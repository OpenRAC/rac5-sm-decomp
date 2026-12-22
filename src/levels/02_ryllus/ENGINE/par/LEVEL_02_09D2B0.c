/* RAC5 role
 * Symbol: func_09D2B0
 * Name: FindParticleTableIndex
 * Kind: descriptive
 * Subsystem: Particles / Table lookup
 * Confidence: high
 * Behavior: Searches the particle table for the entry whose first four words
 *   equal the four words of the supplied key. Returns the index of that entry,
 *   or -1 when there is none.
 * Evidence: D_002AF7CC holds up to 256 entries of 40 bytes followed by the
 *   count of entries in use. The body lies in the address range assigned to
 *   ENGINE/par.cpp (config/levels/source_files.tsv), and PAR_Emit selects
 *   entries of the same table by index. The meaning of the four key words is
 *   not established here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x09D2B0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x09D2B0 */
typedef struct {
    int w[10];
} Entry;

typedef struct {
    Entry ents[256];
    int count;
} Table;

extern Table D_002AF7CC;

int func_09D2B0(int *key)
{
  Entry *e = D_002AF7CC.ents;
  Entry *end = e + D_002AF7CC.count;
  int off = 0;
  for (;;)
  {
    if (e == end)
    {
      return -1;
    }
    if ((((key[0] == e->w[0]) && (key[1] == e->w[1])) && (key[2] == e->w[2])) && (key[3] == e->w[3]))
    {
      return off >> 3;
    }
    off += 8;
    e++;
  }

}
