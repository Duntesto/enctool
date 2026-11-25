# go to root folder regardless of execution place
__script_dir="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
cd "${__script_dir}/..";


test_text='Test text /.,23241\\/2.(#@U!$@)DSN@#*sd}D{S|}"'"'"
into_file="test/testfile.temp"
_key="test_key_123"
echo "$test_text" > $into_file

./build/bin/enctool -k "$_key" 