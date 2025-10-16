# self-extractor

## Overview

This project provides a self-extracting utility written in C. After building the program, it will package itself along with a zip file into a single executable. When run, this executable allows you to:

1. **List the contents** of the embedded zip file.
2. **Extract files** from the zip archive.

The self-extractor works by embedding a zip file (created during the build process) directly into the executable. Once compiled, the program can list or extract any file stored inside it—no external dependencies or configuration needed.

You don't need to worry about setting up any dependencies—just build the project and you're good to go!


## Command-Line Arguments

The program accepts the following commands:

### `-list`
This command lists the contents of the zip archive associated with the executable.

```
./your_program -list
```

### `-from <filename>`
This command extracts and displays the content of a specific file from the zip archive associated with the executable. If you dont want the auto extract feature.

```
./your_program -from filename.txt
```

### `-extract <filename>`
This command extracts and displays the content of a specific file from a zip archive associated with the executable.

```
./your_program -extract filename.txt
```


## Building the Project

To build and run the project, use the following steps:

1. **Compile the build script**:

   > cc -o builder build.c

2. **Run the build script**:

   > ./builder clean run

   This will clean any previous build artifacts (if any), compile the program, and run it.
