# CLI Task Manager (C++)

A more full‑featured command‑line task manager with priorities, due dates, search, and stats.

## Build
```bash
make
```

## Usage
```bash
./task add "Buy milk" -p 2 --due 2026-05-01
./task list --todo
./task done 1
./task stats
```

## Storage
Tasks are stored in `tasks.db` in the project directory.
