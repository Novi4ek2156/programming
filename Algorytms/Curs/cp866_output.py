#!/usr/bin/env python3
"""Convert CP866 output to UTF-8 without delaying interactive prompts."""

import os
import sys


while True:
    chunk = os.read(sys.stdin.fileno(), 4096)
    if not chunk:
        break
    sys.stdout.buffer.write(chunk.decode("cp866").encode("utf-8"))
    sys.stdout.buffer.flush()
