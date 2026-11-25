#!/bin/bash

# initial state
version=0.8
debug_mod=false

# fet flags and arguments
while [ $# -gt 0 ]; do 
    case "$1" in
    --help|-h)
        printf 'Build shell script for the encryption CLI tool enctool. Simply run the script to build the application\nUsage: bash build.sh [-debug|--dbg|-d] [--help|-h] [--version|-v]'
        exit 0
    ;;
    --debug|--dbg|-d)
        debug_mod=true
        shift
        ;;
    --version|-v)
        printf 'Enctool version %s, made by Computer Science students at IAU group 2' "$version" 
        exit 0 
        ;;
    *)
        shift
        ;;
    esac
    
done

# compile-time definitions for C++
gpp_definitions="-DVERSION=${version}"

# change definition based on flags
if $debug_mod; then
    gpp_definitions+=" -DDEBUG"
fi

# change to the root directory of the project
__script_dir="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
cd "${__script_dir}""/..";

# information of the project
__lib_path="./lib"
__source_file_path="./src"
__output_file_path="./build/bin"
__output_file_name="enctool"

# if output folder do not exists, make them
if ! [ -d  $__output_file_path ]; then
    mkdir $__output_file_path;
fi

# compile source code
g++ -I$__lib_path -std=c++26 $__source_file_path"/main.cpp" $__source_file_path"/encUtil.cpp" $__source_file_path"/encUtil.h" -o $__output_file_path"/"$__output_file_name $gpp_definitions