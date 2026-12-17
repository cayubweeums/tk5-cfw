#!/usr/bin/env python3
"""Resolve or fetch the pinned JieLi Linux q32s toolchain (clang/ld/objcopy/objdump).

Resolution order:
  1. TK5_Q32S_BIN environment variable (validated if set)
  2. Cached prefix under --cache-dir (default ~/.cache/tk5-cfw/jieli-toolchain/prefix/q32s/bin)
  3. Download pinned tarball, verify SHA-256, extract into cache prefix, verify binaries

Usage:
  python3 tools/fetch_q32s_toolchain.py --print-bin
"""
from __future__ import annotations

import argparse
import copy
import hashlib
import os
import shutil
import sys
import tarfile
import tempfile
import urllib.request
from pathlib import Path

TOOLCHAIN_URL = (
    "https://jl-update.oss-cn-shenzhen.aliyuncs.com/"
    "jieli-linux-toolchains-20260730.1.tar.xz"
)
TOOLCHAIN_FILENAME = "jieli-linux-toolchains-20260730.1.tar.xz"
TOOLCHAIN_SHA256 = (
    "a1545cddbc451a06bac43eb5cd96d831470c42a97c5c0b1f98879a20fc7647bd"
)
DEFAULT_CACHE_DIR = Path.home() / ".cache" / "tk5-cfw" / "jieli-toolchain"
REQUIRED_TOOLS = ("clang", "ld", "objcopy", "objdump")


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        while chunk := f.read(1 << 20):
            h.update(chunk)
    return h.hexdigest()


def verify_bin_dir(bin_dir: Path) -> Path:
    """Verify q32s/bin directory contains executable clang, ld, objcopy, and objdump."""
    if not bin_dir.is_dir():
        raise FileNotFoundError(f"q32s bin directory not found: {bin_dir}")
    missing = [
        tool
        for tool in REQUIRED_TOOLS
        if not ((bin_dir / tool).is_file() and os.access(bin_dir / tool, os.X_OK))
    ]
    if missing:
        raise FileNotFoundError(
            f"q32s bin directory {bin_dir} missing executable tool(s): {', '.join(missing)}"
        )
    return bin_dir.resolve()


def _download_tarball(url: str, dest: Path) -> None:
    dest.parent.mkdir(parents=True, exist_ok=True)
    fd, tmp_name = tempfile.mkstemp(prefix=f".{dest.name}.", suffix=".part", dir=dest.parent)
    os.close(fd)
    tmp_path = Path(tmp_name)
    try:
        print(f"downloading {url} -> {dest}", file=sys.stderr)
        urllib.request.urlretrieve(url, tmp_path)  # noqa: S310 — pinned JieLi toolchain URL
        got = sha256_file(tmp_path)
        if got != TOOLCHAIN_SHA256:
            raise SystemExit(
                f"SHA-256 mismatch for {dest.name}: got {got}, want {TOOLCHAIN_SHA256}"
            )
        tmp_path.replace(dest)
    except BaseException:
        tmp_path.unlink(missing_ok=True)
        raise


def _extract_tarball(tarball: Path, prefix_dir: Path) -> None:
    """Extract tarball stripping top-level directory into prefix_dir atomically."""
    prefix_dir.parent.mkdir(parents=True, exist_ok=True)
    staging = Path(tempfile.mkdtemp(prefix=".prefix-extract-", dir=prefix_dir.parent))
    try:
        print(f"extracting {tarball.name} -> {prefix_dir}", file=sys.stderr)
        with tarfile.open(tarball, "r:xz") as tf:
            for member in tf.getmembers():
                parts = Path(member.name).parts
                if len(parts) <= 1:
                    continue
                rel = Path(*parts[1:])
                if rel.is_absolute() or ".." in rel.parts:
                    raise SystemExit(f"unsafe archive member path: {member.name}")
                member_copy = copy.copy(member)
                member_copy.name = rel.as_posix()
                if member_copy.islnk():
                    lnk_parts = Path(member_copy.linkname).parts
                    if len(lnk_parts) > 1:
                        member_copy.linkname = Path(*lnk_parts[1:]).as_posix()
                tf.extract(member_copy, staging, set_attrs=True)
        if prefix_dir.exists():
            shutil.rmtree(prefix_dir)
        staging.rename(prefix_dir)
    except BaseException:
        shutil.rmtree(staging, ignore_errors=True)
        raise


def resolve_or_fetch_q32s_bin(
    cache_dir: Path = DEFAULT_CACHE_DIR, *, offline: bool = False
) -> Path:
    env = os.environ.get("TK5_Q32S_BIN")
    if env:
        return verify_bin_dir(Path(env))

    prefix_dir = cache_dir / "prefix"
    cached_bin = prefix_dir / "q32s" / "bin"
    try:
        return verify_bin_dir(cached_bin)
    except FileNotFoundError:
        pass

    tarball = cache_dir / TOOLCHAIN_FILENAME
    if tarball.is_file():
        got = sha256_file(tarball)
        if got != TOOLCHAIN_SHA256:
            raise SystemExit(
                f"cached tarball SHA-256 mismatch ({tarball}): "
                f"got {got}, want {TOOLCHAIN_SHA256}"
            )
    else:
        if offline:
            raise SystemExit(
                f"q32s toolchain not cached at {cached_bin} and --offline was set"
            )
        _download_tarball(TOOLCHAIN_URL, tarball)

    _extract_tarball(tarball, prefix_dir)
    return verify_bin_dir(cached_bin)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--cache-dir",
        type=Path,
        default=DEFAULT_CACHE_DIR,
        help=f"toolchain cache root (default: {DEFAULT_CACHE_DIR})",
    )
    ap.add_argument(
        "--print-bin",
        action="store_true",
        help="print resolved q32s/bin directory path to stdout",
    )
    ap.add_argument(
        "--offline",
        action="store_true",
        help="do not download; resolve only from TK5_Q32S_BIN or existing cache",
    )
    args = ap.parse_args()

    bin_dir = resolve_or_fetch_q32s_bin(args.cache_dir, offline=args.offline)
    if args.print_bin:
        print(bin_dir)
    else:
        print(bin_dir)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
