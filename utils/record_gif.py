#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Record the figure that a program draws as an animated GIF.

The program runs with a stand-in for `gnuplot` first in the PATH. The stand-in
passes the commands to the real gnuplot and sends each drawing to a numbered PNG
file instead of a window. ffmpeg puts the files together. The program needs no
code for this, and no window opens. It records one figure, on Linux and macOS.
The figure must be quiet, so that only draw() draws it.

    python3 utils/record_gif.py build/examples/scenarios/example_scenario_simulation simulation.gif
"""

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

GNUPLOT = "RECORD_GIF_GNUPLOT"
FRAMES = "RECORD_GIF_FRAMES"


def stand_in(arguments: list) -> int:
    """Run as `gnuplot`: the real one, with a PNG file for each drawing."""
    real = os.environ[GNUPLOT]
    # `--version` and `-e` only ask about gnuplot
    if arguments:
        os.execv(real, [real, *arguments])

    frames = Path(os.environ[FRAMES])
    gnuplot = subprocess.Popen(
        [real], stdin=subprocess.PIPE, env={**os.environ, "GNUTERM": "dumb"}
    )

    def send(line: str) -> None:
        gnuplot.stdin.write(line.encode() + b"\n")

    # Nothing outside a figure is drawn on the screen
    send("set terminal dumb")
    send('set output "/dev/null"')
    terminal = ""
    count = 0
    for raw in sys.stdin.buffer:
        line = raw.decode().rstrip("\n")
        command = line.strip()
        if command.startswith("set terminal "):
            terminal = command
            continue
        if command.startswith("set output"):
            continue
        if command.startswith("set multiplot"):
            size = re.search(r" size (\d+,\d+)", terminal)
            font = re.search(r' font "[^"]*"', terminal)
            send(
                "set terminal pngcairo enhanced"
                + (f" size {size[1]}" if size else "")
                + (font[0] if font else "")
            )
            send(f'set output "{frames / f"{count:05d}.png"}"')
            count += 1
        send(line)
        if command == "unset multiplot":
            send("set output")
        gnuplot.stdin.flush()
    gnuplot.stdin.close()
    return gnuplot.wait()


def draw_frames(program: list, directory: Path) -> list:
    """Run the program and return the PNG files of its drawings."""
    real = shutil.which("gnuplot")
    if real is None:
        sys.exit("record_gif: gnuplot is not in the PATH")
    frames = directory / "frames"
    frames.mkdir()
    script = directory / "gnuplot"
    script.write_text(
        "#!/bin/sh\n"
        f"exec {shlex.quote(sys.executable)} -I "
        f'{shlex.quote(str(Path(__file__).resolve()))} --stand-in "$@"\n'
    )
    script.chmod(0o755)

    environment = {
        **os.environ,
        "PATH": f"{directory}{os.pathsep}{os.environ['PATH']}",
        GNUPLOT: real,
        FRAMES: str(frames),
    }
    # A terminal with a size and a font in the library, whatever gnuplot has
    environment["GNUTERM"] = "pngcairo"
    try:
        status = subprocess.run(
            program, env=environment, stdin=subprocess.DEVNULL
        ).returncode
    except OSError as error:
        sys.exit(f"record_gif: cannot run {program[0]}: {error.strerror}")
    if status != 0:
        sys.exit(f"record_gif: the program failed with status {status}")

    # The same drawing twice in a row is one frame, as after a final show()
    drawings = []
    for path in sorted(frames.glob("*.png")):
        if not drawings or path.read_bytes() != drawings[-1].read_bytes():
            drawings.append(path)
    if len(drawings) < 2:
        sys.exit("record_gif: the program did not draw a figure twice")
    return drawings


def write_gif(drawings: list, directory: Path, options) -> None:
    """Put the drawings in a GIF that stops at the last one and starts again."""
    chosen = drawings[:: options.every]
    if chosen[-1] != drawings[-1]:
        chosen.append(drawings[-1])
    sequence = directory / "sequence"
    sequence.mkdir()
    for index, path in enumerate(chosen):
        shutil.copy(path, sequence / f"{index:05d}.png")

    filters = [f"tpad=stop_mode=clone:stop_duration={options.hold}"]
    if options.width:
        filters.append(f"scale={options.width}:-1:flags=lanczos")
    filters.append(
        "split[a][b];"
        f"[a]palettegen=max_colors={options.colors}:stats_mode=full[p];"
        "[b][p]paletteuse=dither=none:diff_mode=rectangle"
    )
    try:
        options.gif.parent.mkdir(parents=True, exist_ok=True)
    except OSError as error:
        sys.exit(f"record_gif: cannot write {options.gif}: {error.strerror}")
    ffmpeg = subprocess.run(
        ["ffmpeg", "-y", "-loglevel", "error", "-nostdin",
         "-framerate", str(options.fps), "-i", str(sequence / "%05d.png"),
         "-filter_complex", ",".join(filters), "-loop", "0",
         str(options.gif)],
    )
    if ffmpeg.returncode != 0:
        sys.exit("record_gif: ffmpeg could not write the GIF")
    print(
        f"{options.gif}: {len(chosen)} frames of {len(drawings)}, "
        f"{len(chosen) / options.fps + options.hold:.1f} s, "
        f"{options.gif.stat().st_size / 1000:.0f} kB"
    )


def main() -> int:
    if sys.argv[1:2] == ["--stand-in"]:
        return stand_in(sys.argv[2:])

    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("program", help="program that draws one figure")
    parser.add_argument("gif", type=Path, help="GIF file to write")
    parser.add_argument("--fps", type=float, default=10, help="frames per second")
    parser.add_argument("--every", type=int, default=1,
                        help="keep one drawing of each N")
    parser.add_argument("--width", type=int,
                        help="width in pixels, the one of the figure by default")
    parser.add_argument("--colors", type=int, default=64, help="from 2 to 256")
    parser.add_argument("--hold", type=float, default=2,
                        help="seconds on the last frame")
    parser.add_argument("--keep-frames", type=Path,
                        help="directory to copy the PNG files to")
    options = parser.parse_args()
    for wrong, message in (
        (options.fps <= 0, "--fps must be more than 0"),
        (options.every < 1, "--every must be 1 or more"),
        (options.width is not None and options.width < 1,
         "--width must be 1 or more"),
        (not 2 <= options.colors <= 256, "--colors must be from 2 to 256"),
        (options.hold < 0, "--hold must be 0 or more"),
        (options.gif.suffix.lower() != ".gif", "the output must end in .gif"),
    ):
        if wrong:
            sys.exit(f"record_gif: {message}")

    if shutil.which("ffmpeg") is None:
        sys.exit("record_gif: ffmpeg is not in the PATH")
    with tempfile.TemporaryDirectory() as temporary:
        directory = Path(temporary)
        drawings = draw_frames([str(Path(options.program).resolve())], directory)
        if options.keep_frames:
            shutil.copytree(directory / "frames", options.keep_frames,
                            dirs_exist_ok=True)
        write_gif(drawings, directory, options)
    return 0


if __name__ == "__main__":
    sys.exit(main())
