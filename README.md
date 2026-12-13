# EncTool

EncTool is a file encryption CLI utility designed and implemented by **team 2** for the **Operating Systems** (CSC331) for **semester 1** at the **college of computer science and information technology** (CCSIT) in **Imam Abdulrahman Bin Faisal University** (IAU).

## How To Build

To build the tool please run the build script located at the project root directory (where `README.md` is located)
```bash
bash ./build/build.sh
```
which can run in any folder.

After building, the executable will be placed in `build/bin/` with the name of `enctool`

## How to Run Tests

To ensure that the the utility works as intended, run the test script at the project root directory (where `README.md` is located)
```bash
bash ./test/test.sh
```
A list of results should show up stating what test failed or succeeded.

## How to Invoke / Use

### Showing the help menu

TO show the help menu, simple call
```bash
./enctool --help
```
in which a help menu will display all commands available.

### Encrypting and Decrypting Files

#### **Same File**
To encrypt and decrypt the same file, simply pass the correct flags and options:
> [!CAUTION]
> Encrypting or decrypting the same file overrides its content. Use it when you are certain you want to override the content of the file.

> [!NOTE]
> The utility is ran in the binary folder located at `build/bin/`, if running from the root directory then run it as `./build/bin/enctool` rather than `./enctool`

**For encryption**, all the required flags are as follows:
```bash
./enctool -k "your key here" -e "your file path here"
```
or
```bash
./enctool -k "your key here" -e -i "your file path here"
```
where `-k` is the key or password that will be used for encryption, `-e` is a flag stating that the operation is encryption, and `-i` is the input flag that states the following is the input file.

**For decryption**, all required flags are as follows:
```bash
./enctool -k "your key here" -d "your file path here"
```
or
```bash
./enctool -k "your key here" -d -i "your file path here"
```
where `-k` is the key or password that will be used for decryption, `-d` is a flag stating that the operation is decryption, and `-i` is the input flag that states the following is the input file.

#### **Distinct Files**
If you want to place the encrypted or decrypted content of the file in a different file, then run the following commands:
> [!CAUTION]
> Encrypting or decrypting the different file overrides the output file's content. Use it when you are certain you want to override the content of the output file.

> [!NOTE]
> The utility is ran in the binary folder located at `build/bin/`, if running from the root directory then run it as `./build/bin/enctool` rather than `./enctool`

**For encryption**, the following are the required:
```bash
./enctool -k "your key here" -e -o "output file path here" "input file path here"
```
or
```bash
./enctool -k "your key here" -e -o "output file path here" -i "input file path here"
```
where `-k` is the key or password that will be used for encryption, `-e` is a flag stating that the operation is encryption, `-o` is the output flag stating the following value is the output file , and `-i` is the input flag that states the following is the input file.

**For decryption**, the following are the required:
```bash
./enctool -k "your key here" -d -o "output file path here" "input file path here"
```
or
```bash
./enctool -k "your key here" -d -o "output file path here" -i "input file path here"
```
where `-k` is the key or password that will be used for decryption, `-d` is a flag stating that the operation is decryption, `-o` is the output flag stating the following value is the output file , and `-i` is the input flag that states the following is the input file.

## Credit / Team Members
|            Name             |     ID     |
| :-------------------------: | :--------: |
| Mohammed Aldubaisi (Leader) | 2250007118 |
|       Hassan alhabas        | 2250007186 |
|     Ibrahim Almatroodi      | 2250000566 |
|        Hassan Salis         | 2250000577 |
|        Hassan Salem         | 2250007031 |
|      Hossam Boukhamsin      | 2250006067 |