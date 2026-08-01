# MP3 Tag Reader and Editor

A command-line application developed in **C** to read and edit **ID3v2.3** metadata of MP3 files using binary file handling.

## Description

This project provides two main functionalities:

- **View**: Reads and displays ID3v2.3 tags such as Title, Artist, Album, Year, Genre, and Comment from an MP3 file.
- **Edit**: Modifies a selected metadata tag while preserving the remaining metadata and original audio content by creating a temporary file and replacing the original file after successful modification.

## Features

- View MP3 metadata
- Edit Title
- Edit Artist
- Edit Album
- Edit Year
- Edit Genre
- Edit Comment
- Validate MP3 file format
- Binary file handling
- Big Endian to Little Endian conversion
- Preserves original audio data

## Project Structure

```
MP3Tag/
│── main.c
│── types.h
│── id3_reader.h
│── id3_reader.c
│── id3_writer.h
│── id3_writer.c
│── sample.mp3
```

## Compilation

```bash
gcc *.c
```

or

```bash
gcc main.c id3_reader.c id3_writer.c -o mp3tag
```

## Usage

### View Tags

```bash
./a.out -v sample.mp3
```

### Edit Title

```bash
./a.out -e -t "New Title" sample.mp3
```

### Edit Artist

```bash
./a.out -e -a "New Artist" sample.mp3
```

### Edit Album

```bash
./a.out -e -A "New Album" sample.mp3
```

### Edit Year

```bash
./a.out -e -y "2025" sample.mp3
```

### Edit Genre

```bash
./a.out -e -g "Rock" sample.mp3
```

### Edit Comment

```bash
./a.out -e -c "New Comment" sample.mp3
```

## Supported ID3 Frames

| Frame ID | Description |
|----------|-------------|
| TIT2 | Title |
| TPE1 | Artist |
| TALB | Album |
| TYER | Year |
| TCON | Genre |
| COMM | Comment |

## Concepts Used

- C Programming
- Structures
- Pointers
- Binary File Handling
- Dynamic Memory Allocation
- Endian Conversion
- Command Line Arguments
- String Handling

## Author

**Ramesh Pandhare**
