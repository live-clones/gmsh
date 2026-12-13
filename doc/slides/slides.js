// Gmsh slides: reveal.js with the beamer layout (16:10), a small syntax
// colouring of the code (as the listings of the beamer slides), and the live
// demos, frames of the web app at https://onelab.info/webapp loaded on demand

// keywords coloured in the listings of .geo, Python and C++ code
const KEYWORDS = {
  geo: ['Point', 'Curve', 'Surface', 'Volume', 'Line', 'Plane', 'Circle', 'Loop', 'Extrude',
        'SetFactory', 'DefineNumber', 'Min', 'Max', 'Step', 'Name', 'Box', 'Sphere',
        'Cylinder', 'BooleanIntersection', 'BooleanUnion', 'BooleanDifference', 'Delete'],
  py: ['import', 'from', 'def', 'for', 'in', 'if', 'else', 'return', 'as'],
  cpp: ['include', 'int', 'double', 'char', 'return', 'std', 'vector', 'pair']
};
function colour(code, lang) {
  const words = KEYWORDS[lang] || [];
  const comment = lang === 'py' ? '#[^\\n]*' : '//[^\\n]*';
  const re = new RegExp(`(${comment})|("[^"\\n]*")|\\b(${words.join('|')})\\b`, 'g');
  const esc = (s) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
  let out = '', last = 0, m;
  while((m = re.exec(code))) {
    out += esc(code.slice(last, m.index));
    const cls = m[1] ? 'cm' : m[2] ? 'st' : 'kw';
    out += `<span class="${cls}">${esc(m[0])}</span>`;
    last = re.lastIndex;
  }
  return out + esc(code.slice(last));
}
for(const el of document.querySelectorAll('pre code[data-lang]'))
  el.innerHTML = colour(el.textContent.replace(/^\n/, ''), el.dataset.lang);

// a demo is loaded only when asked for (the web app is about 50 MB); the
// frame is removed when its slide is left, so that a single copy runs
const WEBAPP = 'https://onelab.info/webapp/onelab.html';
// A model of the slides themselves (data-zip, a zip of demos/ embedded in
// demos/demos.js, with data-open the file to open in it) is handed to the web app
// as a data URL: the app fetches it like any URL, and names it after its last "/"
// (the fragment)
function zipQuery(demo) {
  const url = 'data:application/zip;base64,' + DEMOS[demo.dataset.zip] + '#/' +
    demo.dataset.zip.split('/').pop();
  return 'zip=' + encodeURIComponent(url) + '&open=' + encodeURIComponent(demo.dataset.open || '');
}
document.addEventListener('click', (e) => {
  const b = e.target.closest('.demo button');
  if(!b) return;
  const demo = b.closest('.demo');
  const query = demo.dataset.zip ? zipQuery(demo) : demo.dataset.query;
  const f = document.createElement('iframe');
  f.src = WEBAPP + (query ? '?' + query : '');
  f.allow = 'fullscreen';
  demo.appendChild(f);
});

Reveal.initialize({
  width: 1600, height: 1000, margin: 0.02, hash: true, slideNumber: 'c',
  transition: 'none', backgroundTransition: 'none', controls: true,
  controlsTutorial: false, progress: true, center: false, display: 'flex',
  plugins: [RevealNotes]
});
Reveal.on('slidechanged', (e) => {
  if(e.previousSlide)
    for(const f of e.previousSlide.querySelectorAll('.demo iframe')) f.remove();
});

// Autoplay of the video slides: reveal.js starts videos marked data-autoplay,
// but Safari can refuse that play() (autoplay settings, Low Power Mode). Start
// them here too, muted, and again once they can play; if the browser still
// refuses, show the controls so that a click starts the video
function playVideos(slide) {
  if(!slide) return;
  for(const v of slide.querySelectorAll('video[data-autoplay]')) {
    v.muted = true;
    const go = () => v.play().catch(() => { v.controls = true; });
    if(v.readyState >= 2) go();
    else v.addEventListener('canplay', go, {once: true});
  }
}
Reveal.on('ready', (e) => playVideos(e.currentSlide));
Reveal.on('slidechanged', (e) => playVideos(e.currentSlide));
