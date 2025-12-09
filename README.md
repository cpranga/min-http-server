# Minimal HTTP Server (C++)

Short, focused project to build a minimal HTTP server in C++ (no frameworks). Keep the code clean, small, and well documented.

## Goals
- Serve HTTP requests with basic routing.
- Parse and emit headers correctly.
- Support chunked transfer encoding (read and write).
- Keep dependencies to the standard library / POSIX sockets only.

## Checklist
- [ ] Set up build/run workflow (compiler flags, simple build script or Makefile).
- [ ] Establish project structure and include guards/headers.
- [ ] Accept connections and read requests (blocking is fine initially).
- [ ] Parse request start line (method, target, version).
- [ ] Parse headers into a map; handle `Content-Length`.
- [ ] Implement routing (map paths to handlers).
- [ ] Handle request bodies (respect `Content-Length`).
- [ ] Support chunked request decoding.
- [ ] Build responses with status line, headers, and body.
- [ ] Support chunked response encoding.
- [ ] Add minimal logging for requests/errors.
- [ ] Add basic tests (unit or integration with `curl`/script).
- [ ] Document public interfaces and tricky code paths.
- [ ] Add README notes on usage and limitations.

## Suggested Next Steps
1) Add a tiny build script/Makefile to compile the current server.  
2) Wire a router interface: e.g., map `"/"` → handler function.  
3) Flesh out header parsing robustness; reject malformed requests gracefully.  
4) Implement chunked transfer decoding/encoding.  
5) Add a small test harness or script (e.g., `curl` commands) to verify routes, headers, bodies, and chunked behavior.  
6) Keep the code documented and small—avoid third-party frameworks.

## Running (example)
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -o server src/main.cpp
./server
```

Then hit: `curl -v http://localhost:8080/path?x=1`

## Notes
- Keep everything in standard C++/POSIX; no external frameworks.  
- Start blocking/simple; optimize later if needed.  
- Use comments sparingly to explain non-obvious parsing or protocol bits.
