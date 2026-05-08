# MP3-Viewer-Editor
MP3 Tag Reader and Editor project in C that allows users to view and edit ID3v2 metadata tags in MP3 files. Supports modifying title, artist, album, year, genre, and comments using a command-line interface. Demonstrates file handling, binary file processing, string manipulation, and modular programming concepts. 

## Objective
To develop a command-line MP3 Tag Reader and Editor application that can view and modify ID3v2 metadata tags in MP3 audio files.

## Technologies Used
- C Programming
- File Handling
- Structures
- String Manipulation
- Modular Programming
- ID3v2 Tag Processing

## What is an MP3 Tag Editor
An MP3 Tag Editor is a tool used to read and modify metadata stored inside MP3 audio files. These tags contain information such as title, artist, album, genre, year, and comments.

## Features
- View MP3 metadata tags
- Edit title, artist, album, year, genre, and comments
- Supports ID3v2 tags
- Command-line based interface
- Modular and structured C code

## Supported Edit Options
- `-t` : Edit Title
- `-a` : Edit Artist
- `-A` : Edit Album
- `-y` : Edit Year
- `-g` : Edit Genre
- `-c` : Edit Comment

## Compilation
```bash
gcc *.c -o mp3tag
```

## Run

### View MP3 Tags
```bash
./mp3tag -v sample.mp3
```

### Edit MP3 Tags
```bash
./mp3tag -e -t "New Title" sample.mp3
```

## Concepts Used
- File I/O Operations
- Structures and Enums
- String Handling
- Binary File Processing
- Command Line Arguments

## Author
Pruthvi Raj H
````

