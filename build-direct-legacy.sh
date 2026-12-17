#!/bin/bash
set -eu
cd "$(dirname "$0")"
(cd home && bash build.sh)
python3 check_direct_legacy.py
