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

// The service worker of the web app, which keeps the site on the device: the page
// and all the models when it is installed, and the module of Gmsh and GetDP
// (build/ or build64/, the one the browser runs) when the page asks for it (see
// offline.mjs). The app then starts from this copy, at once and offline too. The
// browser looks for a new version at each visit: it is copied in the background,
// and replaces the old one when it is complete.

// written by deploy.sh: the version, the files, and the version of each module
importScripts('offlineFiles.js');
const siteCache = 'onelab-' + version;
const moduleCache = (dir) => 'onelab-' + dir + modules[dir];
const moduleFiles = ['gmsh.mjs', 'libgmsh.mjs', 'libgmsh.wasm', 'libgmsh.wasm.size'];
const addAll = (cache, urls, mode) =>
  cache.addAll(urls.map((url) => new Request(url, {cache: mode})));

const hasModule = async (dir) =>
  !!await (await caches.open(moduleCache(dir))).match(dir + 'libgmsh.wasm');
const keeping = new Map(); // under way, by directory
// (mode: how the browser uses what it already has, see Request.cache)
function keepModule(dir, mode) {
  if(!keeping.has(dir))
    keeping.set(dir, (async () => {
      if(!await hasModule(dir))
        await addAll(await caches.open(moduleCache(dir)),
                     moduleFiles.map((f) => dir + f), mode);
    })().finally(() => keeping.delete(dir)));
  return keeping.get(dir);
}

addEventListener('install', (e) => e.waitUntil((async () => {
  await addAll(await caches.open(siteCache), files, 'no-cache');
  // the modules of the previous version, if they changed
  const names = await caches.keys();
  for(const dir of Object.keys(modules))
    if(names.some((name) => name.startsWith('onelab-' + dir)))
      await keepModule(dir, 'no-cache');
  await skipWaiting();
})()));

addEventListener('activate', (e) => e.waitUntil((async () => {
  const current = [siteCache, ...Object.keys(modules).map(moduleCache)];
  for(const name of await caches.keys())
    if(name.startsWith('onelab-') && !current.includes(name)) await caches.delete(name);
  await clients.claim();
})()));

// the module the page has just loaded, which the browser needs not download again
addEventListener('message', (e) => {
  const reply = (ok) => e.ports[0].postMessage(ok);
  e.waitUntil(keepModule(e.data, 'force-cache').then(() => reply(true), () => reply(false)));
});

async function respond(request) {
  for(const name of [siteCache, ...Object.keys(modules).map(moduleCache)]) {
    const kept = await caches.match(request, {cacheName: name, ignoreSearch: true,
                                              ignoreMethod: true});
    if(kept) return kept;
  }
  return fetch(request);
}
addEventListener('fetch', (e) => {
  if(!e.request.url.startsWith(registration.scope)) return;
  if(e.request.method === 'GET' || e.request.method === 'HEAD')
    e.respondWith(respond(e.request));
});
