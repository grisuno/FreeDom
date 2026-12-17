# Subsystem: root

## app.py
- Doc: Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL...
- Layer: utility
- Language: py
- Symbols:
  - `read_fuzz_stats` (function, line 30) `def read_fuzz_stats()`
  - `list_unique_crashes` (function, line 39) `def list_unique_crashes()`
  - `run_freedom_headless` (function, line 47) `def run_freedom_headless(payload_path)`

## docker-entrypoint.sh
- Layer: utility
- Language: sh

## docker_run.sh
- Doc: Thin wrapper.
- Layer: utility
- Language: sh

## fuzz.sh
- Doc: Thin wrapper.
- Layer: utility
- Language: sh

## install.sh
- Doc: Exit immediately if a command exits with a non-zero status,
- Layer: utility
- Language: sh

## run_freedom.sh
- Doc: Thin wrapper over the Makefile (single source of truth).
- Layer: utility
- Language: sh
