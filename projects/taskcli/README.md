# Capstone · Task tracker

Build an append-only command-line tracker with four commands. The project combines argument validation, strings, file streams, enums or Boolean state, checked allocation, and a clear ownership boundary between a module and its caller.

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic projects/taskcli/main.c projects/taskcli/store.c -o taskcli
./taskcli tasks.log init
./taskcli tasks.log add "Read the pointers chapter"
./taskcli tasks.log add "Finish the ring queue exercise"
./taskcli tasks.log done 1
./taskcli tasks.log list
```

On Windows, choose `-o taskcli.exe` and run `./taskcli.exe`. Use a fresh path for the example. `init` fails for an existing path.

```text
1 [x] Read the pointers chapter
2 [ ] Finish the ring queue exercise
```

## Build it in stages

1. Use [store.h](store.h) to write the contract. The tracker owns a dynamically allocated array of task records. Each record owns its title inline. Destroy the tracker once after its final use.
2. Implement replay in [store.c](store.c). Read a bounded record, validate its grammar, and apply it. Each valid add appends a new pending task. Each valid completion affects one existing pending task. After processing record `i`, the list represents the state produced by the first `i` records.
3. Dispatch commands in [main.c](main.c). Validate argument counts and completion IDs before accessing data. Load existing state before writing an update. Reject a duplicate completion, an unknown ID, or a malformed file.
4. Add tests for empty stores, capacity growth, repeated commands in separate processes, malformed records, and missing files. The [course verification script](../../tools/check.py) runs these cases in a temporary directory.

## File format and limits

The file is opened in binary mode. Records use a single tab separator and a line feed terminator. `A<TAB>title<LF>` adds a task and assigns the next one-based ID. `D<TAB>id<LF>` completes an existing pending task. IDs use decimal digits with no leading zero. Titles are 1–120 bytes, contain at least one non-space byte, and exclude control bytes (0–31 and 127). Other bytes are preserved, and the display uses the terminal's text encoding.

Replay reads one record at a time but keeps the current task list in memory. For B bytes and N tasks, replay costs O(B) time with O(N) storage, and listing costs O(N) plus the bytes written. Looking up an ID uses direct array indexing.

The CLI is intended for one process at a time. It checks errors from writes and closing the stream, but it does not provide process locking or crash durability. If a write is interrupted, the next replay rejects an incomplete record. Keep a backup before editing or recovering a log by hand.

**Extensions.** Add a command that lists pending tasks, then design a delete record and decide how it affects ID reuse. For concurrent use, research appropriate platform file locking before modifying the write path.
