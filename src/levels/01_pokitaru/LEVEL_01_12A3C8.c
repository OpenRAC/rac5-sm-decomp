/* RAC5 role
 * Symbol: func_12A3C8
 * Name: LoadLevelFiles
 * Kind: descriptive
 * Subsystem: Loading / Level files
 * Confidence: medium
 * Behavior: Loads the data files of the current level. It builds two file
 *   names with the level number and loads the first file. When a buffer exists
 *   and the second file is smaller than 0x1A9000 bytes, it is loaded too.
 *   Returns 1, or 0 without a buffer. The name argument is not read.
 * Evidence: func_129D88 is WAD_Load of the main executable, which repeats a
 *   load until it succeeds, and func_129F40 returns the size of a file from
 *   its header. LEVEL_01:0x0198C8, the start of a level, passes the name of a
 *   level file and reports an error on 0.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x12A3C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x12A3C8 */
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_129D88(char *buf, char *arg, int *out);
extern int GetBufferCachePtr__Fv(void);
extern unsigned int func_129F40(char *buf);
extern int D_0021A7F0;
extern char D_00217FF8[];
extern char D_00218010[];
extern char D_00206E8C[];

int func_12A3C8(const char *name)
{
    char buf1[0x20];
    char buf2[0x20];
    int x;
    int y;
    long h;

    sprintf(buf1, D_00217FF8, D_0021A7F0);
    sprintf(buf2, D_00218010, D_0021A7F0);
    h = func_129D88(buf1, D_00206E8C, 0);
    y = GetBufferCachePtr__Fv();
    if (y == 0)
        return 0;
    if (func_129F40(buf2) < 0x1A9000) {
        func_129D88(buf2, (char *)&x, &y);
        return h != 0;
    }
    return 1;
}
