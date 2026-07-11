/*
  Teem: Tools to process and visualize scientific data and images
  Copyright (C) 2009--2026  University of Chicago
  Copyright (C) 2005--2008  Gordon Kindlmann
  Copyright (C) 1998--2004  University of Utah

  This library is free software; you can redistribute it and/or modify it under the terms
  of the GNU Lesser General Public License (LGPL) as published by the Free Software
  Foundation; either version 2.1 of the License, or (at your option) any later version.
  The terms of redistributing and/or modifying this software also include exceptions to
  the LGPL that facilitate static linking.

  This library is distributed in the hope that it will be useful, but WITHOUT ANY
  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
  PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more details.
  You should have received a copy of the GNU Lesser General Public License
  along with this library; if not, see <https://www.gnu.org/licenses/>.
*/

#include <teem/nrrd.h>
#include <testutil.h>

/*
** Tests:
** formatNRRD_write field ordering with comments present
**
** The NRRD reader requires the "data file:" field to be the last line of a
** detached header.  The writer emitted comments and key/value pairs after the
** field loop, so a header carrying a comment placed the comment after
** "data file:" -- a latent corruption for LIST-form detached writes.  This
** test writes a detached header with a comment and checks that "data file:"
** is the last field line.
*/

int
main(int argc, const char **argv) {
  const char *me;
  Nrrd *nrrd;
  NrrdIoState *nio;
  airArray *mop;
  char *hdrName, line[AIR_STRLEN_HUGE + 1], lastField[AIR_STRLEN_HUGE + 1];
  FILE *fin;
  int sawDataFile;

  AIR_UNUSED(argc);
  me = argv[0];
  mop = airMopNew();
  nrrd = nrrdNew();
  airMopAdd(mop, nrrd, (airMopper)nrrdNuke, airMopAlways);
  nio = nrrdIoStateNew();
  airMopAdd(mop, nio, (airMopper)nrrdIoStateNix, airMopAlways);
  airMopAdd(mop, hdrName = teemTestTmpPath("tdatafilelast.nhdr"), airFree, airMopAlways);

  if (nrrdMaybeAlloc_va(nrrd, nrrdTypeUChar, 2, AIR_SIZE_T(2), AIR_SIZE_T(2))
      || nrrdCommentAdd(nrrd, "a comment that must not follow the data file field")) {
    airMopAdd(mop, biffGetDone(NRRD), airFree, airMopAlways);
    fprintf(stderr, "%s: trouble building nrrd\n", me);
    airMopError(mop);
    return 1;
  }
  /* force a detached header so a "data file:" field is emitted */
  nio->detachedHeader = AIR_TRUE;
  if (nrrdSave(hdrName, nrrd, nio)) {
    airMopAdd(mop, biffGetDone(NRRD), airFree, airMopAlways);
    fprintf(stderr, "%s: trouble writing %s\n", me, hdrName);
    airMopError(mop);
    return 1;
  }

  if (!(fin = fopen(hdrName, "rb"))) {
    fprintf(stderr, "%s: couldn't reopen %s\n", me, hdrName);
    airMopError(mop);
    return 1;
  }
  /* record the last non-empty, non-comment line: it must be "data file:" */
  lastField[0] = '\0';
  sawDataFile = AIR_FALSE;
  while (fgets(line, AIR_STRLEN_HUGE, fin)) {
    if ('\n' == line[0] || '\r' == line[0]) {
      continue; /* blank line separates header from any inline data */
    }
    airStrcpy(lastField, AIR_STRLEN_HUGE + 1, line);
    if (!strncmp(line, "data file:", strlen("data file:"))) {
      sawDataFile = AIR_TRUE;
    }
  }
  fclose(fin);

  if (!sawDataFile) {
    fprintf(stderr, "%s: no \"data file:\" field written\n", me);
    airMopError(mop);
    return 1;
  }
  if (strncmp(lastField, "data file:", strlen("data file:"))) {
    fprintf(stderr, "%s: last header field is |%s|, not \"data file:\"\n", me, lastField);
    airMopError(mop);
    return 1;
  }
  fprintf(stderr, "%s: data file field is last, as required\n", me);
  airMopOkay(mop);
  return 0;
}
