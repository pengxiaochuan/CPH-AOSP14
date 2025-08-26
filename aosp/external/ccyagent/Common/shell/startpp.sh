#!/system/bin/sh

# This script is used to start the pp service with a specified configuration file.
# Usage: startpp.sh [config_file]
CONFIG_FILE="/etc/ac/pp.ini"
if [ -n "$1" ]; then
    CONFIG_FILE="$1"
fi
if [ ! -f "$CONFIG_FILE" ]; then
    echo "error: Configuration file not found: $CONFIG_FILE"
    exit 1
fi
# Start the pp
/system/bin/pp &
if [ $? -ne 0 ]; then
    echo "error: Failed to start pp "
    exit 1
fi
echo "pp started successfully "
