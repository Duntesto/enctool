# go to root folder regardless of execution place
__script_dir="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
cd "${__script_dir}/..";


test_text='Test text /.,23241\\/2.(#@U!$@)DSN@#*sd}D{S|}"'"'"
_file="test/testFile.temp"
_other_file="test/otherTestFile.temp"
_key="test_key_123"
echo "$test_text" > $_file

