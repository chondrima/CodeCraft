import argparse
import json
import subprocess
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

WEB = Path(__file__).resolve().parent
PROJECT = WEB.parent
COMPILER = PROJECT / "src" / "compiler"
MAX_SOURCE_BYTES = 64 * 1024


class Handler(BaseHTTPRequestHandler):
    def send_content(self, status, content_type, body):
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def send_json(self, status, **data):
        self.send_content(
            status, "application/json", json.dumps(data).encode("utf-8")
        )

    def do_GET(self):
        if self.path == "/":
            self.send_content(200, "text/html; charset=utf-8",
                              (WEB / "index.html").read_bytes())
        else:
            self.send_error(404)

    def do_POST(self):
        if self.path != "/run":
            self.send_error(404)
            return

        local_origin = f"http://127.0.0.1:{self.server.server_port}"
        if self.headers.get("Origin") not in (None, local_origin):
            self.send_json(403, error=f"Open the compiler at {local_origin}.")
            return

        try:
            length = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            self.send_json(400, error="Invalid request length.")
            return

        if not 0 < length <= MAX_SOURCE_BYTES:
            self.send_json(400, error="Enter source code up to 64 KB.")
            return

        source = self.rfile.read(length)
        try:
            result = subprocess.run(
                [str(COMPILER)], input=source, capture_output=True,
                cwd=PROJECT, timeout=3,
            )
        except subprocess.TimeoutExpired:
            self.send_json(408, error="The compiler exceeded the 3-second time limit.")
            return
        except OSError:
            self.send_json(503, error="Could not start the compiler. Build src/compiler first.")
            return

        self.send_json(
            200, exit_code=result.returncode,
            stdout=result.stdout.decode("utf-8", errors="replace"),
            stderr=result.stderr.decode("utf-8", errors="replace"),
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Run the local mini compiler UI.")
    parser.add_argument("--open", action="store_true", help="Open the default browser.")
    args = parser.parse_args()
    port = 0 if args.open else 8000

    with ThreadingHTTPServer(("127.0.0.1", port), Handler) as server:
        url = f"http://127.0.0.1:{server.server_port}"
        print(f"Mini Compiler is running at {url}", flush=True)
        if args.open and not webbrowser.open(url):
            print(f"Open {url} in your browser.", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
