# Twinfold

A file organiser with a C++ core and a C# desktop app. It sorts the files in a folder into subfolders by type, such as Documents, Images and Archives.

> Work in progress. Features are being added step by step: the command-line tool works today, and the Avalonia desktop app is just starting.

## Features

- Sorts files into subfolders by extension (Documents, Images, Music, Videos, Code, Archives, Other)
- `--view-only` shows where each file would go without moving anything
- Never overwrites: if a file with the same name exists, it's renamed, for example `report (1).pdf`
- Skips hidden files such as `.DS_Store`
- Works across drives (falls back to copy and delete)

## Building

You need CMake 3.16+, a C++17 compiler (clang++ or g++) and the .NET 11 SDK.

```sh
./build.sh                                # C++ core and CLI
dotnet run --project src/Twinfold.App     # desktop app
```

## Usage

```sh
./build/organiser <folder>               # sort the files in <folder>
./build/organiser <folder> --view-only   # preview without moving anything
```

## License

MIT. See [LICENSE](LICENSE).
