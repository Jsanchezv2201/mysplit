# mysplit

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Standard: C11](https://img.shields.io/badge/Standard-C11-brightgreen.svg)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![URJC](https://img.shields.io/badge/University-URJC-red.svg)](https://www.urjc.es/)

A lightweight, efficient file splitting utility written in C. Split large files into smaller chunks with customizable byte sizes.

## 🚀 Features

- **Binary-safe**: Handles any file type (text, binary, executables)
- **Memory efficient**: Uses buffered I/O with configurable chunk sizes
- **Error handling**: Comprehensive error checking and informative messages
- **POSIX compliant**: Works on Linux, macOS, and BSD systems
- **Zero dependencies**: Pure C with standard library only
- **Fast**: Optimized for performance with direct file operations

## 📋 Description

`mysplit` splits a file into multiple smaller files, each containing a specified number of bytes. Output files are named with a three-digit prefix (000, 001, 002, ...) followed by the original filename.

### Use Cases

- Split large files for email attachments
- Distribute files across multiple storage devices
- Process large datasets in chunks
- Backup files in manageable segments
- Transfer large files over unreliable networks

## 🔧 Installation

### Building from Source

```bash
git clone https://github.com/Jsanchezv2201/mysplit.git
cd mysplit
make
```

### System-wide Installation

```bash
sudo make install
```

### Uninstall

```bash
sudo make uninstall
```

## 💡 Usage

```bash
mysplit N file
```

### Arguments

- `N` - Number of bytes per chunk (positive integer)
- `file` - Input file to split

### Examples

```bash
# Split a 10MB file into 1MB chunks
mysplit 1048576 largefile.dat

# Split a document into 1KB pieces
mysplit 1024 document.txt

# Split a video into 100MB chunks
mysplit 104857600 video.mp4
```

### Output Files

Files are named with zero-padded three-digit prefixes:

```
Original file: document.txt
Output files:
  000document.txt (first N bytes)
  001document.txt (next N bytes)
  002document.txt (next N bytes)
  ...
```

### Common Byte Sizes

| Size | Bytes | Example |
|------|-------|---------|
| 1 KB | 1024 | `mysplit 1024 file` |
| 1 MB | 1048576 | `mysplit 1048576 file` |
| 10 MB | 10485760 | `mysplit 10485760 file` |
| 100 MB | 104857600 | `mysplit 104857600 file` |

## 🧪 Testing

Run the included test suite:

```bash
make test
```

This creates a 10KB test file, splits it into 1KB chunks, and verifies the output.

## 🔍 Technical Details

### Implementation

- **Language**: C11
- **I/O**: Buffered binary file operations (`fread`/`fwrite`)
- **Memory**: Dynamic allocation with error checking
- **Error Handling**: Proper cleanup and informative error messages
- **Naming**: Uses `snprintf` for safe filename generation

### Error Handling

The program handles:
- Invalid arguments
- File access errors
- Memory allocation failures
- Read/write errors
- Output filename length overflow

### Performance

- Single-pass file reading
- Configurable buffer size (= chunk size)
- Minimal memory footprint
- No temporary files

## 📊 Algorithm

1. Validate input arguments
2. Open input file in binary mode
3. Allocate buffer of size N
4. Read N bytes at a time
5. Write each chunk to numbered output file
6. Close files and free memory

## 🛠️ Development

### Compilation Flags

```bash
-Wall -Wextra -Werror  # All warnings as errors
-std=c11               # C11 standard
-pedantic              # Strict standard compliance
-O2                    # Optimization level 2
```

### Code Quality

- Follows K&R style
- Comprehensive error checking
- Memory-safe operations
- No memory leaks
- Clean exit on all paths

## 📄 Exit Codes

- `0` - Success
- `1` - Error (invalid arguments, file error, I/O error)

## ⚠️ Limitations

- Maximum 1000 output files (000-999)
- Output filename length limited by `PATH_MAX`
- Requires sufficient disk space for all chunks

## 🤝 Contributing

Contributions are welcome! Areas for improvement:

- [ ] Add option to specify output filename pattern
- [ ] Support for file reassembly
- [ ] Progress bar for large files
- [ ] Option to limit number of output files
- [ ] Checksum generation for verification

## 📚 Educational Context

This project was developed as part of the **Operating Systems** course at Universidad Rey Juan Carlos (URJC), demonstrating:

- File I/O operations in C
- Dynamic memory management
- Error handling strategies
- Binary data manipulation
- POSIX file operations

## 📖 Related Tools

- `split` - GNU coreutils file splitter
- `cat` - Concatenate files (for reassembly)
- `dd` - Low-level data copying

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👨‍💻 Author

**Juan Sánchez**
- GitHub: [@Jsanchezv2201](https://github.com/Jsanchezv2201)
- University: Universidad Rey Juan Carlos (URJC)

## 🔗 Related Projects

- [photocall](https://github.com/Jsanchezv2201/photocall) - Photo collection organizer
- [Shell-Scripts-Collection](https://github.com/Jsanchezv2201/Shell-Scripts-Collection) - POSIX shell scripts
- [Concurrent-TCP-GroupChat](https://github.com/Jsanchezv2201/Concurrent-TCP-GroupChat) - TCP chat server

## ⭐ Acknowledgments

- Operating Systems course at URJC
- C programming community

---

*Built with ❤️ for learning system programming in C*
