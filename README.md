# Dosya Oku — Binary File Reader (Console)

**Author:** M. Emre TURHAN (meturhan@hotmail.com) | Student ID: 051213082  
**Year:** ~2008–2009  
**Language:** C++ (Visual C++ 2005)  
**Platform:** Windows Console Application  
**Project:** Visual Studio 2005 (`.vcproj`)

## Overview

A C++ console application that reads and displays records from structured binary data files. It parses a format specification file, opens a data file, and displays the contents of a specific record's fields in both hexadecimal and text formats.

This is the reader counterpart to the [dosya-1-generator](https://github.com/meturhan/dosya-1-generator).

## How It Works

### Command-Line Usage
```
Dosya_oku.exe <format_file> <data_file> <record_index>
```

| Argument | Description |
|----------|-------------|
| `format_file` | Path to the format specification text file |
| `data_file` | Path to the binary data file |
| `record_index` | Zero-based index of the record to display |

### Format Specification File

Same format used by the generator — CSV-like lines defining each field:
```
Gamer,String,10,4-6,"******"
Score,Integer,5,10000-1000000
Date,String,10,"2008****##"
```

Each line: `Name,Type,Size,Range,Pattern`

### Reading Algorithm

1. **Parse format file** into a matrix (`form[20][5]`) using `ListeyeEkle()`
2. **Calculate record size** by summing all field byte sizes using `kayitAlaniHesapla()`
3. **Seek to the specified record** in the data file
4. **Read and display each field:**

#### String Fields
- Reads `size` bytes from the file position: `record_index * record_size + field_offset`
- Displays each byte in hexadecimal
- Displays the complete string as ASCII text

#### Integer Fields
- Skips `(size - sizeof(int))` padding bytes (filled with spaces by the generator)
- Reads 4 bytes as an `int` via `fread(&randInt, sizeof(int), 1, d)`
- Displays the integer value in hexadecimal
- Displays the integer value in decimal

### Output Format

For each field, the program prints:
- Hex bytes in parentheses: `( 68 65 6c 6c 6f ... )`
- Text interpretation (raw string or integer value)

## Key Functions

| Function | Purpose |
|----------|---------|
| `ListeyeEkle(string str)` | Parses a format line into the field matrix |
| `kayitAlaniHesapla()` | Calculates total record byte size |
| `dosyadanOku(data_file, kacinciKayit, kayitAlani)` | Reads and displays the specified record |

## Example

Reading record index 0 from the sample data file:
```
Dosya_oku.exe format_file.txt data_file.dat 0
```

Output:
```
( 4a 6f 68 6e 20 20 20 20 20 20 )     John      
( 1a371 )    678321
( 32 30 30 38 31 32 33 34 20 20 )     20081234
```

## How to Build

Open `Dosya_oku.sln` in Visual Studio 2005. Build in either Debug or Release configuration. Uses precompiled headers.

## See Also

- [dosya-1-generator](https://github.com/meturhan/dosya-1-generator) — Generates the data files this reader processes
- [rafige-random-generator](https://github.com/meturhan/rafige-random-generator) — C# equivalent generator
- [fivi-file-viewer](https://github.com/meturhan/fivi-file-viewer) — C# file viewer with the same functionality
