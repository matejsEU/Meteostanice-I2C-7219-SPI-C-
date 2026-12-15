"""-lstm8 only for SDCC older than 4.6.5: newer SDCC links its split STM8 libraries itself,
so -lstm8 adds a second copy (ASlink-Warning ... found more than once)."""
import shutil
import subprocess

import pytest

from conftest import ROOT

MAKEFILES = ["Makefile", ".make/Makefile-sdcc", ".make/Makefile-sdccrm"]


@pytest.mark.parametrize("makefile", MAKEFILES)
@pytest.mark.parametrize("version, wanted", [
    ("4.1.0", True), ("4.4.0", True), ("4.5.20", True), ("4.6.4", True),
    ("4.6.5", False), ("4.6.10", False), ("4.7.0", False), ("4.10.0", False), ("5.0.0", False),
])
def test_lstm8_by_sdcc_version(tmp_path, makefile, version, wanted):
    # a throwaway project without ../SPLSPL: the Makefile deletes build output
    # and the SPL library when the SDCC version changes
    project = tmp_path / "proj"
    shutil.copytree(ROOT / ".make", project / ".make",
                    ignore=shutil.ignore_patterns("vscode", "__pycache__"))
    shutil.copy(ROOT / makefile, project / "Makefile")
    sdcc = tmp_path / "sdcc"
    sdcc.write_text(f'#!/bin/sh\necho "SDCC : mcs51/z80/stm8 TD- {version} #12345 (Linux)"\n')
    sdcc.chmod(0o755)

    proc = subprocess.run(
        ["make", "-s", "--no-print-directory", f"CC={sdcc}",
         "--eval", "print-cflags: ; @echo $(CFLAGS)", "print-cflags"],
        cwd=project, capture_output=True, text=True)

    assert proc.returncode == 0, proc.stderr
    flags = proc.stdout.split()
    assert "-mstm8" in flags
    assert ("-lstm8" in flags) == wanted
