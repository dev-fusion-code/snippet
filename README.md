# snippet — Terminal Snippet Manager

A lightweight CLI tool written in C for saving, organizing, and searching text snippets from the terminal.

## Clone

```bash
git clone https://github.com/dev-fusion-code/snippet.git
cd snippet
```

## Build

**Linux / macOS:**
```bash
gcc snippet.c -o snippet
```

**Windows (MinGW):**
```bash
gcc snippet.c -o snippet.exe
```

**Windows (WSL):**
```bash
gcc snippet.c -o snippet
```

## Install (Optional)

To use `snippet` from anywhere instead of `./snippet`, add it to your PATH:

**Linux / macOS:**
```bash
sudo cp snippet /usr/local/bin/
```

**Windows (MinGW):**
```bash
copy snippet.exe C:\Windows\
```

After this you can simply run:

```
snippet save "some text"
snippet list
```

## Usage

```
snippet <command> [args]
```

| Command | Description |
|---|---|
| `save "text"` | Save a new snippet |
| `list` | List all snippets with index and tag |
| `delete <index>` | Remove a snippet by index |
| `search "keyword"` | Find snippets matching a keyword |
| `tag <index> "tag"` | Assign or update a tag on a snippet |
| `export <filename>` | Export all snippets to a file |
| `import <filename>` | Import snippets from a file |
| `flush` | Clear all snippets |
| `credits` | Show credits |
| `--version` | Show version |
| `help` | Show help message |

## Examples

**Save useful commands you keep forgetting:**
```bash
snippet save "tar -xzf archive.tar.gz"
snippet save "git reset --soft HEAD~1"
snippet save "docker ps -a --format 'table {{.Names}}\t{{.Status}}'"
```

**Organize with tags:**
```bash
snippet tag 1 "archive"
snippet tag 2 "git"
snippet tag 3 "docker"
snippet list
# 1: [archive] tar -xzf archive.tar.gz
# 2: [git] git reset --soft HEAD~1
# 3: [docker] docker ps -a --format 'table {{.Names}}\t{{.Status}}'
```

**Quickly find what you need:**
```bash
snippet search "docker"
# 3: [docker] docker ps -a --format 'table {{.Names}}\t{{.Status}}'
```

**Backup and share your snippets:**
```bash
snippet export my_commands.txt
snippet flush
snippet import my_commands.txt
```

## How It Works

- Snippets are stored in `snippets.txt` (one per line)
- Tags use a `text||tag` format internally
- All data persists on disk until manually flushed
- No external dependencies — just standard C

> ⚠️ Snippets are stored in plain text. Do not use this to store passwords or sensitive data.
