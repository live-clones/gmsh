// Gmsh web app - Copyright (C) 2026-2027 C. Geuzaine and J.-F. Remacle
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// What the app shows while no model is open, over the empty scene: the models and
// tutorials that deploy.sh puts in the page, opened on the spot. They are there
// before Gmsh is loaded: a model picked in the meantime is opened once it is.

import {$, setStatus} from './app.mjs';
import {installed} from './offline.mjs';
import {installApp} from './statusbar.mjs';

let ready = null; // what opens a model, once Gmsh is loaded (see startReady())
let picked = null; // what was picked before: its element, and what to do then

// (nothing to show in a page not made by deploy.sh)
export function showStart(show) {
  $('start').hidden = !show || !$('start').querySelector('.card');
}
// is the list shown, and nothing picked yet?
export const starting = () => !$('start').hidden && !picked;

// (the site in another tab if a model is open, which leaving the page would lose)
$('home').addEventListener('click', () => {
  $('home').target = $('model').textContent ? '_blank' : '';
});

// (element marked, if it has to wait)
function pick(element, text, action) {
  if(ready) {
    action();
    return;
  }
  if(picked) picked.element.classList.remove('picked');
  picked = {element, action};
  element.classList.add('picked');
  setStatus(text + ' once Gmsh and GetDP are loaded...');
}
$('startNew').addEventListener('click', () =>
  pick($('startNew'), 'Starting a new model', () => ready.create()));
$('start').addEventListener('click', (e) => {
  const card = e.target.closest('a.card');
  // (a new tab, if asked)
  if(!card || e.ctrlKey || e.metaKey || e.shiftKey) return;
  e.preventDefault();
  const p = new URL(card.href).searchParams;
  const model = {zip: p.get('zip'), open: p.get('open') || '', href: card.href};
  pick(card, 'Opening ' + card.querySelector('.title').textContent,
       () => ready.open(model));
});

// Gmsh is loaded: open() opens a model of the list, {zip, open, href}, and
// create() a new one
export function startReady(functions) {
  ready = functions;
  if(picked) {
    const {element, action} = picked;
    element.classList.remove('picked');
    picked = null;
    action();
  }
}

// How to install the app: a button where the browser offers it (Chrome, Edge,
// Android), in words on an iPhone or an iPad (which says it is a Mac, with a touch
// screen), nothing once it is installed
const offer = () => { $('install').hidden = !window.installPrompt; };
offer();
window.addEventListener('beforeinstallprompt', offer);
window.addEventListener('appinstalled', offer);
$('installButton').addEventListener('click', () => installApp().then(offer));
const ios = /iPhone|iPad|iPod/.test(navigator.userAgent) ||
  (navigator.platform === 'MacIntel' && navigator.maxTouchPoints > 1);
$('installIOS').hidden = !ios || installed();
