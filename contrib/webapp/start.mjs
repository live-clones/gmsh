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

// The tabs, links to the sections of the list (#gmsh...), and the search, which
// shows the cards with all its words in any of them (in the title or the note, that
// of the front page of the site for a featured model, or in the headings)
const tabs = [...document.querySelectorAll('#startBar nav a[href^="#"]')];
const sections = [...document.querySelectorAll('#start section')];
const plain = (text) => text.normalize('NFD').replace(/\p{M}/gu, '').toLowerCase();
const featured = {};
for(const card of $('featured').querySelectorAll('.card'))
  featured[card.href] = card.textContent;
const found = []; // {parts, section, text}, the parts: the card, its group...
for(const section of sections.filter((s) => s.id !== 'featured')) {
  const cards = section.querySelectorAll('.card');
  for(const card of cards) {
    const group = card.parentElement, title = group.previousElementSibling;
    const parts = title.tagName === 'H3' ? [card, group, title] : [card, group];
    found.push({parts, section, text: plain(
      [section.querySelector('h2'), ...parts.slice(2), card].map((e) => e.textContent)
        .join(' ') + ' ' + (featured[card.href] || ''))});
  }
  if(cards.length)
    tabs.find((a) => a.hash === '#' + section.id).insertAdjacentHTML(
      'beforeend', ` <span class="count">${cards.length}</span>`);
}
function showTab() {
  // (a word and its plural find the same)
  const words = plain($('startFind').value).split(/\s+/).filter((w) => w)
    .map((w) => w.replace(/(..)s$/, '$1'));
  const find = words.length > 0;
  const id = sections.some((s) => '#' + s.id === location.hash) ?
    location.hash.slice(1) : 'featured';
  $('start').classList.toggle('find', find);
  for(const a of tabs) a.classList.toggle('on', !find && a.hash === '#' + id);
  for(const s of sections) s.classList.toggle('on', !find && s.id === id);
  for(const {parts} of found)
    for(const e of parts) e.classList.toggle('miss', find);
  const hits = found.filter((f) => find && words.every((w) => f.text.includes(w)));
  for(const {parts, section} of hits) {
    for(const e of parts) e.classList.remove('miss');
    section.classList.add('on');
  }
  $('startNone').hidden = !find || hits.length > 0;
  $('start').scrollTop = 0;
}
showTab();
$('startFind').addEventListener('input', showTab);
window.addEventListener('hashchange', showTab);
for(const a of tabs)
  a.addEventListener('click', () => { $('startFind').value = ''; showTab(); });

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
