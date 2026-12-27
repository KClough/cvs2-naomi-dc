#!/bin/sh
# Capcom vs. SNK 2 for BananaOS on the RG DS Plus: everything is in cvs2-rgds/ (launch.sh)
exec sh "$(cd "$(dirname "$0")" && pwd)/cvs2-rgds/launch.sh" "$@"
