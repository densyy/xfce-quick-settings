#!/bin/sh
set -eu
cd "$(dirname "$0")"
sh ./deps.sh
sh ../common/desktop.sh
echo "Done. Add 'Quick Settings' from the XFCE panel item list."
