#!/bin/sh
# Upload the slides of a Gmsh User Meeting to gmsh.info/user_meeting/YEAR/slides/
#
# The PDFs are not in git: they are kept in YEAR/slides/ (ignored by git) and
# copied to the web site with this script, while the pages themselves are
# published by the CI with the documentation. PDFs that cannot be published yet
# (e.g. while waiting for the agreement of the speaker) go in YEAR/pending/,
# which is never uploaded.
#
# Usage: ./upload_slides.sh YEAR [-n]    (-n: show what would be done)

set -e
cd "$(dirname "$0")"
YEAR=$1
DRY=$2
SERVER=geuzaine@gmsh.info
DEST=.wwwgmsh/user_meeting/$YEAR/slides/

if [ -z "$YEAR" ] || [ ! -f "$YEAR/index.html" ]; then
  echo "usage: $0 YEAR [-n]  (YEAR/index.html must exist)"; exit 1
fi

# every PDF linked from the page must be here, and every PDF here should be linked
missing=0
for f in $(grep -o 'href="slides/[^"]*"' "$YEAR/index.html" | sed 's/href="slides\///; s/"$//' | sort -u); do
  if [ ! -f "$YEAR/slides/$f" ]; then echo "missing: $YEAR/slides/$f"; missing=1; fi
done
for f in "$YEAR"/slides/*; do
  [ -f "$f" ] || continue
  grep -q "href=\"slides/$(basename "$f")\"" "$YEAR/index.html" || echo "not linked from the page: $f"
done
[ $missing = 0 ] || { echo "some linked PDFs are missing: nothing uploaded"; exit 1; }

ssh $SERVER "mkdir -p $DEST"
rsync -av $DRY "$YEAR/slides/" "$SERVER:$DEST"
