/* Tiferet: la app queda guardada en el aparato y abre sin internet. Los modelos no pasan por aquí: la app los baja una vez y los guarda. */
const V="mesa-9b9a131a6a93",SHELL=["./", "index.html", "manifest.webmanifest", "icons/icon-180.png", "icons/icon-192.png", "icons/icon-512.png", "icons/favicon.svg", "icons/favicon-32.png", "modelos/turbores/turbores.js", "modelos/ort/ort.wasm.bundle.min.js", "modelos/ort/ort.webgpu.bundle.min.js", "modelos/ort/ort.json", "modelos/da2/da2.json", "modelos/cosas/cosas.json", "modelos/etam/etam.json", "fuentes/hanken-grotesk-latin-wght-normal.woff2", "fuentes/newsreader-latin-opsz-normal.woff2"];
self.addEventListener('install',e=>e.waitUntil(caches.open(V).then(c=>c.addAll(SHELL)).then(()=>self.skipWaiting())));
self.addEventListener('activate',e=>e.waitUntil(caches.keys().then(ks=>Promise.all(ks.filter(k=>k.startsWith('mesa-')&&k!==V).map(k=>caches.delete(k)))).then(()=>self.clients.claim())));
self.addEventListener('fetch',e=>{const r=e.request;if(r.method!=='GET')return;const u=new URL(r.url);if(u.origin!==self.location.origin)return;
  e.respondWith((async()=>{const c=await caches.open(V);let hit=await c.match(r,{ignoreSearch:true});if(!hit&&r.mode==='navigate')hit=await c.match('index.html');if(hit)return hit;
    try{return await fetch(r);}catch(err){return new Response('Sin conexión',{status:503,statusText:'sin conexion'});}})());});
