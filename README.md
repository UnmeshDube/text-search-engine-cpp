# Text Search Engine (C++ CLI)

## Description
A command-line based text search engine that lets users repeatedly search for words or phrases in `input.txt`, count occurrences, and display matching lines.

## Features
- Keyword and phrase search
- Case-insensitive matching
- Displays matching lines with line numbers
- Shows match count per line
- Counts total occurrences
- Keeps searching until the user types `exit`
- Handles empty searches and no-match results

## Tech Used
- C++
- STL (vectors, strings, algorithms)
- File Handling

## How to Run
From the project folder:

```bash
g++ main.cpp -o app
./app
```

On Windows PowerShell:

```powershell
g++ main.cpp -o app.exe
.\app.exe
```

## Usage
After running the program, enter a word or phrase at the `Search>` prompt.

```text
Search> text
Search> problem solving
Search> exit
```

The program reads from `input.txt`, so keep that file in the same folder as the executable.
