# Copyright (C) 2026 lovlydev.
# SPDX-License-Identifier: AGPL-3.0-only
#
# This file is part of Gramix.
#
# See LICENSE for details.

"""Run the production location rules against a local stub collector."""
import http.client
import pathlib
import subprocess
import tempfile
import time
from http.server import BaseHTTPRequestHandler, HTTPServer
from threading import Thread


class Collector(BaseHTTPRequestHandler):
    def do_POST(self):
        self.send_response(204)
        self.end_headers()

    do_OPTIONS = do_POST


def status(port, method, path):
    conn = http.client.HTTPConnection("127.0.0.1", port, timeout=2)
    try:
        conn.request(method, path)
        return conn.getresponse().status
    finally:
        conn.close()


with tempfile.TemporaryDirectory() as tmp, HTTPServer(("127.0.0.1", 0), Collector) as upstream:
    Thread(target=upstream.serve_forever, daemon=True).start()
    server = pathlib.Path("deploy/telemetry/nginx.conf.example").read_text(encoding="utf-8")
    server = server.replace("listen 80;", "listen 127.0.0.1:18081;")
    server = server.replace("127.0.0.1:3010", f"127.0.0.1:{upstream.server_port}")
    config = pathlib.Path(tmp, "nginx.conf")
    config.write_text("daemon off; pid nginx.pid; error_log stderr; events {} http {"
                      "client_body_temp_path body; proxy_temp_path proxy; fastcgi_temp_path fastcgi;"
                      "uwsgi_temp_path uwsgi; scgi_temp_path scgi;" + server + "}")
    proc = subprocess.Popen(["nginx", "-p", tmp, "-c", str(config)])
    try:
        for _ in range(100):
            if proc.poll() is not None:
                raise RuntimeError("nginx failed to start")
            try:
                status(18081, "GET", "/")
                break
            except ConnectionRefusedError:
                time.sleep(0.05)
        for method, path, expected in [
            ("POST", "/api/send", 204), ("OPTIONS", "/api/send", 204),
            ("GET", "/api/send", 403), ("GET", "/", 404),
            ("POST", "/api/auth/login", 404), ("GET", "/api/websites", 404),
        ]:
            actual = status(18081, method, path)
            assert actual == expected, (method, path, actual, expected)
    finally:
        proc.terminate()
        proc.wait()
        upstream.shutdown()
