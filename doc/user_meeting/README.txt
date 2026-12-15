Gmsh User Meetings, published at https://gmsh.info/user_meeting/

  index.html          the list of the meetings
  YEAR/index.html     the page of the meeting of YEAR, with its pictures
  YEAR/slides/        the PDFs of the presentations (not in git)
  YEAR/pending/       PDFs waiting for the agreement of their authors (not in
                      git, never uploaded)
  upload_slides.sh    copies YEAR/slides/ to the web site

The pages are copied to the web site by the doc_official_snapshot CI job, like
doc/news. The PDFs are too heavy for git: they are uploaded directly, with

  ./upload_slides.sh 2026

which first checks that every PDF linked from YEAR/index.html is present (and
lists the PDFs that are not linked), then copies YEAR/slides/ to
gmsh.info/user_meeting/YEAR/slides/ without deleting anything there.

To add a presentation: put its PDF in YEAR/slides/ (lowercase name of the first
author(s), e.g. coustet.pdf), add a link in the programme next to the talk
title (<a class="slides" href="slides/coustet.pdf">slides</a>), commit the page
and run upload_slides.sh.

For a new meeting: copy the previous YEAR/ folder (without slides/ and
pending/), update its page, and add it to index.html; /news/ (doc/news) can
then redirect to the new page.
