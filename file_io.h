
#ifndef FILE_IO_H
#define FILE_IO_H

// Reads line 1 and line 2 of the file. Both buffers must have LINE_BUFFER_SIZE characters.
// Returns false if the file cannot be opened or does not contain two lines of acceptable length.
bool readTwoLines(const char* path, char* firstLine, char* secondLine);

// Writes the text and a new line to the file. Returns false on failure.
bool writeResult(const char* path, const char* text);

#endif
