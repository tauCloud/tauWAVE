"""Run examples/client.toml against a local page and compare three request paths."""
import argparse
from contextlib import contextmanager
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
import shutil
import socket
import subprocess
import threading
import time

HOST = "127.0.0.1"
PROXY = HOST, 1080
CONFIG = Path(__file__).resolve().with_name("client.toml")


class Dashboard(BaseHTTPRequestHandler):
    def do_GET(self):
        body = b"orders: 3\n"
        self.send_response(200)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, *args):
        pass


@contextmanager
def wave_process(wave):
    with socket.socket() as probe:
        probe.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        probe.bind(PROXY)
    proc = subprocess.Popen([wave, "run", "-c", CONFIG], stdout=subprocess.DEVNULL)
    try:
        deadline = time.monotonic() + 10
        while proc.poll() is None:
            try:
                with socket.create_connection(PROXY, timeout=0.3):
                    break
            except ConnectionRefusedError:
                if time.monotonic() >= deadline:
                    raise SystemExit("WAVE did not start listening on port 1080.")
                time.sleep(0.05)
        if proc.poll() is not None:
            raise SystemExit("WAVE stopped during startup. Check examples/client.toml.")
        yield
    finally:
        if proc.poll() is None:
            proc.terminate()
        try:
            proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()


def request(label, *options):
    # -q ignores user curlrc files. Override NO_PROXY for the two explicit proxy paths.
    args = ["curl", "-q", "-fsS", "--max-time", "5", "--noproxy", "" if options else "*"]
    try:
        response = subprocess.check_output([*args, *options, "http://127.0.0.1:8080/orders"])
    except subprocess.CalledProcessError as error:
        raise SystemExit(f"{label} failed (curl exit {error.returncode})") from error
    if response.strip() != b"orders: 3":
        raise SystemExit("Unexpected response from the local dashboard.")
    print(f"{label:<14} {response.decode().strip()}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wave", default="tauwave", help="path to the tauwave executable")
    args = parser.parse_args()
    wave = shutil.which(args.wave)
    if not wave:
        parser.error("tauwave not found. Pass --wave /path/to/tauwave or see docs/BUILD.md.")
    if not shutil.which("curl"):
        parser.error("This example needs curl.")
    with HTTPServer((HOST, 8080), Dashboard) as site:
        worker = threading.Thread(target=site.serve_forever, daemon=True)
        worker.start()
        try:
            request("direct")
            with wave_process(wave):
                request("SOCKS5", "--proxy", "socks5://127.0.0.1:1080")
                request("HTTP CONNECT", "--proxy", "http://127.0.0.1:1080", "--proxytunnel")
        finally:
            site.shutdown()
            worker.join()


if __name__ == "__main__":
    try:
        main()
    except OSError as error:
        raise SystemExit(f"{error}. Check loopback ports 1080 and 8080.") from error
