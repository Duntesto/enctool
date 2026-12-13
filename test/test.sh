# go to root folder regardless of execution place
__script_dir="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
cd "${__script_dir}/..";

executable_location=build/bin/enctool

_test_text='Test text /.,23241\\/2.(#@U!$@)DSN@#*sd}D{S|}"'"'"
_test_number=0
_failure=0
_original_file=test/ogTestFile.temp
_file1="test/testFile1.temp"
_file2="test/testFile2.temp"
_key="test_key_123"
_key_alt="key_test_321"
echo "$_test_text" > "$_original_file"
echo "$_test_text" > "$_file1"

# check if encrypting the same file works (overrides the original file)
"$executable_location" -k "$_key" -e "$_file1"
_test_number=$((_test_number + 1)) 
    # if the content of the file encrypted is equal to the content of the original file, then the test failed
if cmp -s "$_original_file" "$_file1"; then
    _failure=1
    _test_result="failed"
else
    _test_result="succeeded"
fi
printf '%s %d result: %s
' "Test number" $_test_number "$_test_result"



# check if decrypting the same file works (overrides the original file)
"$executable_location" -k "$_key" -d "$_file1"
_test_number=$((_test_number + 1)) 
    # if the content of the file decrypted is not equal to the content of the original file, then the test failed
if ! cmp -s "$_original_file" "$_file1"; then
    _failure=1
    _test_result="failed"
else
    _test_result="succeeded"
fi
printf '%s %d result: %s
' "Test number" $_test_number "$_test_result"



# check if encrypting different files works (overrides the output file)
    # reset the content
echo "$_test_text" > "$_file1"
"$executable_location" -k "$_key" -e -o "$_file2" -i "$_file1"
_test_number=$((_test_number + 1))
    # if the content of the output file equals the original file 
        # or the content of the output file is equal to the input file
    # then the test failed
if cmp -s "$_original_file" "$_file2" || cmp -s "$_file1" "$_file2"; then
    _failure=1
    _test_result="failed"
else
    _test_result="succeeded"
fi
printf '%s %d result: %s
' "Test number" $_test_number "$_test_result"



# check if decrypting different files works (overrides the output file)
"$executable_location" -k "$_key" -d -o "$_file1" -i "$_file2"
_test_number=$((_test_number + 1)) 
# if the content of the output file not equals the original file 
        # or the content of the output file is equal to the input file
    # then the test failed
if ! cmp -s "$_original_file" "$_file1" || cmp -s "$_file1" "$_file2"; then
    _failure=1
    _test_result="failed"
else
    _test_result="succeeded"
fi
printf '%s %d result: %s
' "Test number" $_test_number "$_test_result"



# check if encrypting and decrypting the same file works with different keys (overrides the file)
    # reset the content
echo "$_test_text" > "$_file1"
"$executable_location" -k "$_key" -e "$_file1"
"$executable_location" -k "$_key_alt" -d "$_file1"
_test_number=$((_test_number + 1)) 
    # if the content of the original file equals the decrypted file with different key, then the test failed
if cmp -s "$_original_file" "$_file1"; then
    _failure=1
    _test_result="failed"
else
    _test_result="succeeded"
fi
printf '%s %d result: %s\n' "Test number" $_test_number "$_test_result"

# check if encrypting and decrypting the different files work with different keys (overrides the output file file)
    # reset the content
echo "$_test_text" > "$_file1"
"$executable_location" -k "$_key" -e -o "$_file2" -i "$_file1"
"$executable_location" -k "$_key_alt" -d -o "$_file1" -i "$_file2"
_test_number=$((_test_number + 1)) 
    # if the decrypted (with different key) output file is equal to the original file, then the test failed
if cmp -s "$_original_file" "$_file1" ; then
    _failure=1
    _test_result="failed"
else
    _test_result="succeeded"
fi
printf '%s %d result: %s\n' "Test number" $_test_number "$_test_result"



rm "$_original_file" "$_file1" "$_file2"
exit $_failure