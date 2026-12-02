"""Compile and check the C tutorial programs with GCC or Clang."""

import argparse
import os
from pathlib import Path
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parent.parent


def run(executable, *args, input_text=None, output=None, error=None):
    result = subprocess.run(
        [str(executable), *(str(arg) for arg in args)],
        input=input_text,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=15,
        check=False,
    )
    if error is None:
        correct = result.returncode == 0 and not result.stderr
        if output is not None:
            correct = correct and result.stdout == output
    else:
        correct = result.returncode != 0 and error in result.stderr and not result.stdout
    if not correct:
        raise RuntimeError(
            f"{executable.name} {args!r} returned {result.returncode}\n"
            f"stdout={result.stdout!r}\nstderr={result.stderr!r}"
        )
    return result.stdout


def check_examples(build, work, threads):
    fixtures = {
        "01_hello": "Hello, C!\n",
        "03_control": (
            "2 prime\n3 prime\n4 composite\n5 prime\n6 composite\n7 prime\n"
            "8 composite\n9 composite\n10 composite\n11 prime\n"
        ),
        "04_functions": "iterative=6 recursive=6\n",
        "05_arrays": "row 0: 6\nrow 1: 15\n",
        "07_pointers": "observed=12\n20 12 30\n",
        "08_memory": "length=9 capacity=16 last=64\n",
        "09_records": "count=17\nratio=0.75\n",
        "12_bits": "read=1 write=0 execute=1\noctets=12 34 decoded=1234\n",
        "13_algorithms": "1 3 3 6 8\nlower_bound(3)=1 lower_bound(9)=5\n",
        "14_structures": "stack:20\nstack:10\nqueue:2\nqueue:3\nqueue:4\n",
        "15_debugging": "search checks passed\n",
    }
    for name, expected in fixtures.items():
        run(build(name, f"examples/{name}.c"), output=expected)

    types_demo = run(build("02_types", "examples/02_types.c"))
    if not types_demo.startswith(
        "quotient=3 remainder=1 average=3.5\ninteger division: -3 remainder -1\n"
    ):
        raise RuntimeError(f"Unexpected arithmetic output: {types_demo!r}")

    strings = build("06_strings", "examples/06_strings.c")
    run(strings, input_text="  -42  \n", output="value=-42\n")
    run(strings, input_text=" 0", output="value=0\n")
    run(strings, input_text=" " * 126 + "7\n", output="value=7\n")
    run(strings, input_text="", error="expected an input line")
    for text in ("\n", "12x\n", "9" * 100 + "\n"):
        run(strings, input_text=text, error="expected one decimal int")
    run(strings, input_text="9" * 128 + "\n", error="overlong")

    files = build("10_files", "examples/10_files.c")
    sample = work / "sample.txt"
    sample.write_bytes(b"a\nb")
    run(files, sample, output="bytes=3 newlines=1\n")
    sample.write_bytes(b"a\nb\n")
    run(files, sample, output="bytes=4 newlines=2\n")
    sample.write_bytes(b"")
    run(files, sample, output="bytes=0 newlines=0\n")
    run(files, work / "absent.txt", error="absent.txt")

    module = build("11_modules", "examples/modules/main.c", "examples/modules/order.c")
    run(module, output="-1 0 3 3\n")

    advanced = run(build("16_advanced", "examples/16_advanced.c"))
    base = "restored=1234 output=4.0 8.0 type=double\n"
    if advanced not in (base, base + "events=1\n"):
        raise RuntimeError(f"Unexpected advanced output: {advanced!r}")

    if threads:
        thread_demo = build("16_threads", "examples/16_threads.c", extra=["-pthread"])
        run(thread_demo, output="threaded sum=21\n")

    distance = build("17_library", "examples/17_library.c", extra=["-lm"])
    run(distance, "3", "4", output="distance=5.000\n")
    run(distance, "-3", "4", output="distance=5.000\n")
    run(distance, "0", "0", output="distance=0.000\n")
    for invalid in ("NaN", "Inf", "3x", "1e9999", ""):
        run(distance, invalid, "2", error="coordinates must be finite")


def check_exercises(build):
    expected = {
        "01-foundations": "area=28\nP01-P09 passed\n",
        "02-arrays-and-text": "P10-P16 passed\n",
        "03-memory-and-algorithms": "P17-P24 passed\n",
        "04-data-structures": "P25-P28 passed\n",
    }
    for name, output in expected.items():
        run(build(name, f"practice/solutions/{name}.c"), output=output)


def check_capstone(build, work):
    taskcli = build("taskcli", "projects/taskcli/main.c", "projects/taskcli/store.c")
    log = work / "tasks.log"
    run(taskcli, log, "list", error="cannot open the log")
    run(taskcli, log, "init", output="")
    run(taskcli, log, "list", output="")

    titles = ["Read pointers", "Trace a queue", "Third", "Fourth", "x" * 120]
    for title in titles:
        run(taskcli, log, "add", title, output="")
    run(taskcli, log, "done", "1", output="")
    expected = "".join(
        f"{index} [{'x' if index == 1 else ' '}] {title}\n"
        for index, title in enumerate(titles, 1)
    )
    run(taskcli, log, "list", output=expected)
    before = log.read_bytes()
    run(taskcli, log, "init", error="cannot create")
    run(taskcli, log, "done", "1", error="no pending task")
    run(taskcli, log, "done", "6", error="no pending task")
    for bad_id in ("0", "01", "-1", "1x", "9" * 128):
        run(taskcli, log, "done", bad_id, error="positive decimal integer")
    for bad_title in ("", "   ", "x" * 121):
        run(taskcli, log, "add", bad_title, error="title must contain")
    run(taskcli, log, "add", error="usage:")
    if log.read_bytes() != before:
        raise RuntimeError("Rejected commands changed the task log")

    broken = work / "broken.log"
    records = (
        (b"A\tvalid\nD\t2\n", "invalid log record"),
        (b"A\tvalid\nD\t1\nD\t1\n", "invalid log record"),
        (b"A\tlast", "incomplete final log record"),
        (b"A\tpart\x00ial\n", "invalid or overlong"),
        (b"\n", "invalid log record"),
        (b"A\t" + b"x" * 250 + b"\n", "invalid or overlong"),
    )
    for contents, error in records:
        broken.write_bytes(contents)
        run(taskcli, broken, "list", error=error)
        run(taskcli, broken, "add", "extra", error=error)
        if broken.read_bytes() != contents:
            raise RuntimeError("A corrupt log was modified")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.environ.get("CC", "gcc"), help="compiler executable")
    parser.add_argument("--sanitize", action="store_true", help="enable ASan and UBSan")
    parser.add_argument("--threads", action="store_true", help="build the optional C threads example")
    options = parser.parse_args()
    flags = ["-std=c17", "-Wall", "-Wextra", "-Wpedantic", "-Werror"]
    if options.sanitize:
        flags += ["-g", "-O1", "-fsanitize=address,undefined", "-fno-omit-frame-pointer"]

    with tempfile.TemporaryDirectory(prefix="c-tutorial-") as directory:
        work = Path(directory)
        build_count = 0

        def build(name, *files, extra=()):
            nonlocal build_count
            executable = work / (name + (".exe" if os.name == "nt" else ""))
            subprocess.run(
                [
                    options.cc, *flags, *(str(ROOT / file) for file in files),
                    "-o", str(executable), *extra,
                ],
                cwd=ROOT,
                check=True,
                timeout=60,
            )
            build_count += 1
            return executable

        check_examples(build, work, options.threads)
        check_exercises(build)
        check_capstone(build, work)
        print(f"Verified {build_count} programs, all 28 exercises, and task tracker behavior.")


if __name__ == "__main__":
    main()
