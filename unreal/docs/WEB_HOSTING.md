# Hosting the UE 5.9 Wasm build on Cloudflare

The current Worker proxies raw.githubusercontent.com — that cannot serve a
UE build (file sizes, range requests, headers). The staged `Wasm/` output
goes to object/static hosting (R2 or Pages) behind the Worker, which adds:

- `Cross-Origin-Opener-Policy: same-origin` and
  `Cross-Origin-Embedder-Policy: require-corp` on `index.html` and `sw.js`
  (wasm threads need SharedArrayBuffer, which needs cross-origin isolation)
- `Cross-Origin-Resource-Policy: same-origin` on every file
- Byte-range requests answered 206 with raw bytes; no on-the-fly gzip
  (the stage already contains `.br` files — serve with
  `Content-Encoding: br` where the file name says so)
- MIME: `application/wasm` for `.wasm`
- `Cache-Control: no-cache` for `index.html`/`sw.js`; long cache for
  hashed pak/iostore chunks

Worker sketch (finalise against the real staged file list at v0.5):

```js
export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    const res = await env.BUILD.fetch(request); // R2/Pages binding
    const headers = new Headers(res.headers);
    headers.set("Cross-Origin-Resource-Policy", "same-origin");
    if (url.pathname.endsWith("/") || url.pathname.endsWith("index.html") || url.pathname.endsWith("sw.js")) {
      headers.set("Cross-Origin-Opener-Policy", "same-origin");
      headers.set("Cross-Origin-Embedder-Policy", "require-corp");
      headers.set("Cache-Control", "no-cache");
    }
    if (url.pathname.endsWith(".wasm")) headers.set("Content-Type", "application/wasm");
    return new Response(res.body, { status: res.status, headers });
  }
};
```

Never upload the `Wasm-Debug/` folder (symbol map).
