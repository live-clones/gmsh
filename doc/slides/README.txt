Gmsh: a general overview, with the new features of Gmsh 5 -- slides as a web
page (reveal.js), from the beamer slides of the Gmsh course
(course/general_overview.tex).

  index.html     the slides
  slides.css     the style (Fira Sans, left-aligned titles, the logos in the
                 footer)
  slides.js      reveal.js setup, colouring of the code, live demos
  images/        the pictures; most are rendered by Gmsh 5 (those of the new
                 features come from the Gmsh 5 paper); images/src has the
                 scripts of seam_mesh.jpg (python3 seam.py seam.brep, then
                 python3 param.py), of the transparent crankshaft of
                 shader_gallery.jpg (shader_transparent.py) and of the GUI
                 screenshots boolean.jpg and onelab.jpg (gui_capture.cpp,
                 built against the Gmsh library)
  fonts/         Fira Sans and Fira Mono (SIL Open Font License, see
                 fonts/FIRA-LICENSE.txt)
  reveal/        reveal.js 6.0.2 (MIT)

The slides need no build step: open index.html directly, or through any web
server (e.g. "python3 -m http.server" in this directory). Keys: arrows or space to move, F
for full screen, O for the overview, S for the speaker notes.

The live demos load the Gmsh web app of https://onelab.info/webapp in a frame,
only when their button is pressed, with a model of the slides: the zips of
demos/, embedded in demos/demos.js (so that the deck also works from a local
file) and handed to the app as data URLs. After changing a zip, regenerate
demos.js with:

  cd demos && (echo "const DEMOS = {"; for z in *.zip; do
    echo "  'demos/$z': '$(base64 < $z | tr -d '\n')',"; done; echo "};") > demos.js

The slides are part of the documentation tarball ("make doc", see
CMakeLists.txt), which the CI unpacks on gmsh.info: they are published with
the documentation, at https://gmsh.info/dev/doc/slides/ for the development
snapshot and https://gmsh.info/doc/slides/ for releases.
