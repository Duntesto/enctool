# go to root folder regardless of execution place
__script_dir="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
cd "${__script_dir}/..";


test_text='Test text /.,23241\\/2.(#@U!$@)DSN@#*sd}D{S|}"'"'"
_file="test/testFile.temp"
_other_file="test/otherTestFile.temp"
_key="test_key_123"
echo "$test_text" > $_file

# encrypt file content and place result in same file
./build/bin/enctool -k "$_key" -e "$_file"

# check if the file has been encrypted (original content =/= encrypted content), execute if not
if cmp -s "$_file" <(printf '%s\n' "$test_text"); then
    # will execute if the original content and the encrypted content are the same (failed encryption)
    printf 'Test failed: same file encryption failed' >&2
    rm "$_file"
    exit 1
fi

# decrypt file content and place result in same file
./build/bin/enctool -k "$_key" -d "$_file"

# check if the file has been decrypted (original content == decrypted content), execute if not
if ! cmp -s "$_file" <(printf '%s\n' "$test_text"); then
    # will execute if the original content and the decrypted content are different (failed decryption)
    printf 'Test failed: same file decryption failed' >&2
    cat "$_file"
    rm "$_file"
    exit 1
fi

touch "$_other_file"

# encrypt into another file 
./build/bin/enctool -k "$_key" -e -o "$_other_file" "$_file"

# check if the file has been encrypted (original content =/= encrypted content)
if cmp -s "$_other_file" <(printf '%s\n' "$test_text"); then
    # will execute if the original content and the encrypted content are the same (failed encryption)
    printf 'Test failed: different file encryption failed' >&2
    rm "$_file" "$_other_file"
    exit 1
fi

# decrypt file content and place result in same file
./build/bin/enctool -k "$_key" -d -o "$_file" "$_other_file"

# check if the file has been decrypted (original content == decrypted content)
if ! cmp -s "$_file" <(printf '%s\n' "$test_text"); then
    # will execute if the original content and the decrypted content are different (failed decryption)
    printf 'Test failed: different file decryption failed' >&2
    rm "$_file" "$_other_file"
    exit 1
fi

rm "$_file" "$_other_file"