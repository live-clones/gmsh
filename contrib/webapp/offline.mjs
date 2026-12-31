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

// The module to load, and the copy of the site kept on the device by the service
// worker (sw.js)

// The module: the 64-bit one (build64/, Memory64: up to 16 GB) where the
// browser can run it and the site has it, else the 32-bit one (build/, 4 GB);
// ?wasm=32 or ?wasm=64 in the address chooses
const memory64 = WebAssembly.validate(new Uint8Array(
  [0, 97, 115, 109, 1, 0, 0, 0, 5, 3, 1, 4, 1])); // a memory of 64-bit addresses
export async function buildDirectory() {
  const want = new URLSearchParams(location.search).get('wasm');
  if(want === '32' || !memory64) return './build/';
  if(want === '64') return './build64/';
  try {
    const r = await fetch(new URL('./build64/libgmsh.wasm', import.meta.url), {method: 'HEAD'});
    if(r.ok) return './build64/';
  } catch(e) {}
  return './build/';
}

// opened from the home screen or the desktop?
export const installed = () =>
  matchMedia('(display-mode: standalone)').matches || navigator.standalone === true;

// changed() is called when a new version of the site has replaced the one this
// page comes from
export function onNewVersion(changed) {
  const sw = navigator.serviceWorker;
  if(sw && sw.controller) sw.addEventListener('controllerchange', changed, {once: true});
}

// Keep the site and the module of a directory; true once all of it is there
export async function keepOffline(dir) {
  if(!('serviceWorker' in navigator)) return false;
  try {
    await navigator.serviceWorker.register('sw.js', {updateViaCache: 'none'});
    const {active} = await navigator.serviceWorker.ready;
    // (not to be deleted when the device runs out of space)
    if(installed() && navigator.storage && navigator.storage.persist)
      navigator.storage.persist();
    return await new Promise((resolve) => {
      const channel = new MessageChannel();
      channel.port1.onmessage = (e) => resolve(e.data);
      active.postMessage(dir.replace('./', ''), [channel.port2]);
    });
  } catch(e) {
    return false;
  }
}
