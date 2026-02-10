# Examples

This directory contains example files and usage demonstrations for `mysplit`.

## Basic Examples

### Example 1: Split a Text File

```bash
# Create a sample text file
echo "This is a test file with multiple lines" > sample.txt
echo "Second line of text" >> sample.txt
echo "Third line of text" >> sample.txt

# Split into 20-byte chunks
../mysplit 20 sample.txt

# Result:
# 000sample.txt - first 20 bytes
# 001sample.txt - next 20 bytes
# 002sample.txt - remaining bytes
```

### Example 2: Split a Binary File

```bash
# Create a 1MB test file
dd if=/dev/urandom of=data.bin bs=1M count=1

# Split into 256KB chunks
../mysplit 262144 data.bin

# Result:
# 000data.bin (256KB)
# 001data.bin (256KB)
# 002data.bin (256KB)
# 003data.bin (256KB)
```

### Example 3: Split for Email Attachments

```bash
# Split large document for email (25MB limit)
../mysplit 26214400 presentation.pdf

# Files under 25MB each:
# 000presentation.pdf
# 001presentation.pdf
# ...
```

## Reassembly

To reassemble split files:

```bash
# Concatenate all parts back together
cat 0*sample.txt > sample_restored.txt

# Verify with checksums
md5sum sample.txt sample_restored.txt
```

## Advanced Usage

### Scripted Splitting

```bash
#!/bin/bash
# split_all.sh - Split all files in directory

for file in *.dat; do
    echo "Splitting $file..."
    ../mysplit 1048576 "$file"
done
```

### With Compression

```bash
# Compress then split
gzip largefile.iso
../mysplit 104857600 largefile.iso.gz

# To restore:
cat 0*largefile.iso.gz > largefile.iso.gz
gunzip largefile.iso.gz
```

## Size Calculations

```bash
# Calculate bytes for specific MB size
echo $((25 * 1024 * 1024))  # 25MB = 26214400 bytes

# Or use bc
echo "25 * 1024 * 1024" | bc
```

## Cleanup

```bash
# Remove all test files
rm -f *.txt *.bin 0*
```
