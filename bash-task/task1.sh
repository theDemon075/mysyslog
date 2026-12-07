#!/bin/bash

show_help() {
    echo "Usage: $0 [OPTIONS]"
    echo "-u, --users          Users and home directories"
    echo "-p, --processes      Running processes"
    echo "-h, --help           Show help"
    echo "-l, --log PATH       Save output to a file"
    echo "-e, --errors PATH    Save errors to a file"
}

show_users() {
    if ! { getent passwd | awk -F: '{print $1 "\t" $6}' | LC_ALL=C sort; } 2>/dev/null; then
        echo "Error: cannot list users" >&2
        return 1
    fi
}

show_processes() {
    if ! ps -eo pid,user,comm --sort=pid 2>/dev/null; then
        echo "Error: cannot list processes" >&2
        return 1
    fi
}

check_path() {
    local path="$1"
    local dir
    dir=$(dirname -- "$path")
    if [[ -z "$path" || ! -d "$dir" || ! -x "$dir" ]]; then
        echo "Error: invalid path: $path" >&2
        return 1
    fi
    if [[ -e "$path" || -L "$path" ]]; then
        if [[ ! -f "$path" || ! -w "$path" ]]; then
            echo "Error: cannot write to $path" >&2
            return 1
        fi
    elif [[ ! -w "$dir" ]]; then
        echo "Error: cannot write to $dir" >&2
        return 1
    fi
}

set_log() {
    check_path "$1" && exec > "$1"
}

set_errors() {
    check_path "$1" && exec 2> "$1"
}

set -o pipefail
users=0
processes=0
help=0
log_set=0
errors_set=0

args=$(getopt -q -o uphl:e: -l users,processes,help,log:,errors: -- "$@")
parse_status=$?
# GNU getopt quotes the arguments before they are passed to eval.
eval set -- "$args"
while [[ $# -gt 0 ]]; do
    case "$1" in
        -u|--users) users=1; shift ;;
        -p|--processes) processes=1; shift ;;
        -h|--help) help=1; shift ;;
        -l|--log) log_path="$2"; log_set=1; shift 2 ;;
        -e|--errors) error_path="$2"; errors_set=1; shift 2 ;;
        --) shift; break ;;
        *) break ;;
    esac
done

if (( errors_set )); then
    set_errors "$error_path" || exit 1
fi
if (( parse_status != 0 || $# != 0 )); then
    echo "Error: invalid arguments. Use --help." >&2
    exit 2
fi
if (( log_set )); then
    if (( errors_set )) && [[ "$log_path" -ef "$error_path" ]]; then
        echo "Error: output and error files must differ" >&2
        exit 1
    fi
    set_log "$log_path" || exit 1
fi
if (( help || (!users && !processes) )); then
    show_help
    exit 0
fi
status=0
if (( users )); then show_users || status=1; fi
if (( processes )); then show_processes || status=1; fi
exit "$status"
