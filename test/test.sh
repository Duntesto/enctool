# go to root folder regardless of execution place
__script_dir="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
cd "${__script_dir}""/..";

# encrypt test
build/bin/enctool -k "GrandTesting" -e -o "test/file2.txt" -i "test/file1.txt"

# decrypt test
build/bin/enctool -k "GrandTesting" -d -o "test/file3.txt" -i "test/file2.txt"