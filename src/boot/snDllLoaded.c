/* RAC5 role
 * Symbol: snDllLoaded
 * Name: snDllLoaded
 * Kind: recovered
 * Subsystem: Runtime / SN modules
 * Confidence: high
 * Behavior: Finishes the load of a module: links its symbols, enters it in
 *   the module table, reports its own load status through the second argument,
 *   tells the debugger and runs the load callback of the module. Returns 0, or
 *   the error code of the step that failed.
 * Evidence: The boot symbol table names this address. func_1E9AD00 checks
 *   the module and func_01E9B5A8 links it between snAllBreaksOut and
 *   snAllBreaksIn. func_01E9B998 enters it in the table and gives its number,
 *   and the text at snDllFormat announces a loaded DLL.
 * Scope: SCUS_976.15, BOOT 0x01E9BB58, one placement
 */

/* USA boot 0x01E9BB58, 324 bytes. */
struct snDllModule {
  char pad0[0x14];
  int f14;
  void (*f18) (void);
  int f1c;
  int f20;
  int f24;
};

struct snDllStat {
  int pad0;
  int pad4;
  int a;
  int b;
  int c;
};

extern int snDebugFlag;
struct snDllEntry { int pad0; int pad4; int a; };
extern struct snDllEntry snDllTable[];
extern const char snDllFormat[];
extern int func_1E9AD00 (struct snDllModule *);
extern int func_01E9B5A8 (struct snDllModule *, struct snDllModule *);
extern int func_01E9B998 (int, struct snDllModule *);
extern void snAllBreaksOut (void);
extern int snAllBreaksIn (void);
extern void snNotifyDebugger (void);
extern int printf (const char *, ...);

int
snDllLoaded (struct snDllModule *m, int *reason)
{
  int h, r, ok;

  if (reason)
    *reason = 0;
  h = func_1E9AD00 (m);
  if (h)
    return h;
  snAllBreaksOut ();
  h = func_01E9B5A8 (m, m);
  if (h)
    {
      snAllBreaksIn ();
      return h;
    }
  if (reason && m->f24)
    *reason = m->f20;
  r = func_01E9B998 (m->f14, m);
  ok = (r >= 0) ? 0 : 6;
  snAllBreaksIn ();
  if (ok)
    return ok;
  if (snDebugFlag == 0)
    snNotifyDebugger ();
  else if (snDebugFlag == 1)
    printf (snDllFormat, r, snDllTable[r].a,
            *(int *) ((char *) &snDllTable[r] + 12),
            *(int *) ((char *) &snDllTable[r] + 16),
            snDllTable[r].a);
  if (m->f18)
    m->f18 ();
  return 0;
}
