"""Command-line entry point for project diagnostics."""

from __future__ import annotations

import argparse
import json
import platform
import sys


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="roblox-webcam-vr",
        description="Diagnostics for the Roblox webcam VR prototype.",
    )
    parser.add_argument(
        "--system-info",
        action="store_true",
        help="Print basic OS and Python information.",
    )
    return parser


def main() -> int:
    args = build_parser().parse_args()
    if args.system_info:
        print(
            json.dumps(
                {
                    "platform": platform.platform(),
                    "python": sys.version.split()[0],
                    "os_name": platform.system(),
                },
                indent=2,
            )
        )
        return 0

    build_parser().print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
