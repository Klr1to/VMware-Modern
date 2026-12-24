"""Per-user installer for VMwareModern on Linux."""
import argparse
import fcntl
import hashlib
import json
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
HOME = Path.home()
DATA = Path(os.getenv("XDG_DATA_HOME") or HOME / ".local/share")
STATE = Path(os.getenv("XDG_STATE_HOME") or HOME / ".local/state") / "vmware-modern"
THEME = DATA / "themes/VMwareModern"
FILES = {
    "gtk.css": THEME / "gtk-3.0/gtk.css",
    "home.css": THEME / "gtk-3.0/home.css",
    "modern.so": THEME / "modern.so",
    "vmware-modern": HOME / ".local/bin/vmware-modern",
    "vmware-modern.desktop": DATA / "applications/vmware-modern.desktop",
}
MANIFEST = STATE / "installation.json"
VERSION = "1.0.0"


def check():
    for tool in ("cc", "pkg-config", "vmware"):
        if not shutil.which(tool):
            raise RuntimeError(f"Missing executable: {tool}")
    subprocess.run(["pkg-config", "--atleast-version=3.24", "gtk+-3.0"], check=True)
    for base in (DATA, HOME / ".themes", Path("/usr/local/share"), Path("/usr/share")):
        path = base / ("themes" if base != HOME / ".themes" else "") / "adw-gtk3-dark/gtk-3.0/gtk.css"
        if path.is_file():
            return path
    raise RuntimeError("Install adw-gtk3-dark first (missing gtk-3.0/gtk.css).")


def build(stage):
    base = check()
    flags = subprocess.check_output(["pkg-config", "--cflags", "--libs", "gtk+-3.0"], text=True)
    subprocess.run(["cc", "-O2", "-Wall", "-fPIC", "-shared", "-Wl,-z,defs",
                    str(ROOT / "src/modern.c"), "-o", str(stage / "modern.so"),
                    *shlex.split(flags)], check=True)
    css = (ROOT / "gtk-3.0/gtk.css").read_text()
    css = css.replace("file:///usr/share/themes/adw-gtk3-dark/gtk-3.0/gtk.css", base.as_uri())
    (stage / "gtk.css").write_text(css)
    shutil.copyfile(ROOT / "gtk-3.0/home.css", stage / "home.css")
    shutil.copyfile(ROOT / "vmware-modern", stage / "vmware-modern")
    (stage / "vmware-modern").chmod(0o755)
    launcher = str(FILES["vmware-modern"])
    if any(c in launcher for c in ('"', '\\', '$', '`', '\n', '\r', '%')):
        raise RuntimeError("Unsupported character in launcher path.")
    desktop = stage / "vmware-modern.desktop"
    desktop.write_text(f"""[Desktop Entry]
Type=Application
Name=VMware Modern
Comment=Run VMware Workstation with the VMwareModern GTK theme
Comment[ru]=Запустить VMware Workstation с темой VMwareModern
Exec="{launcher}" %U
Icon=vmware-workstation
StartupWMClass=vmware
Categories=System;Emulator;
Terminal=false
""")
    if shutil.which("desktop-file-validate"):
        subprocess.run(["desktop-file-validate", str(desktop)], check=True)
    print(f"Build OK. Base theme: {base}")


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def replace(src, dest):
    dest.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
        new = Path(tmp) / "new"
        shutil.copy2(src, new)
        os.replace(new, dest)


def snapshot():
    backup = Path(tempfile.mkdtemp(prefix="backup-", dir=STATE))
    for key, path in FILES.items():
        if path.is_symlink() or (path.exists() and not path.is_file()):
            raise RuntimeError(f"Refusing to replace non-regular file: {path}")
        if path.exists():
            shutil.copy2(path, backup / key)
    (backup / "files.json").write_text(json.dumps({
        key: digest(backup / key) for key in FILES if (backup / key).exists()
    }))
    return backup


def restore(backup):
    saved = json.loads((backup / "files.json").read_text())
    for key, checksum in saved.items():
        if key not in FILES or digest(backup / key) != checksum:
            raise RuntimeError(f"Invalid backup: {backup}")
    for key, dest in FILES.items():
        if key in saved:
            replace(backup / key, dest)
        else:
            dest.unlink(missing_ok=True)


def change(args, stage):
    paths = {key: str(path) for key, path in FILES.items()}
    old = json.loads(MANIFEST.read_text()) if MANIFEST.exists() else None
    if old and old["paths"] != paths:
        raise RuntimeError("Use the original HOME and XDG_DATA_HOME for this installation.")
    if not old and (args.status or args.uninstall):
        print("No managed installation.")
        return
    if old:
        changed = [key for key, path in FILES.items()
                   if not path.is_file() or digest(path) != old["hashes"][key]]
        if args.status:
            print("Version:", old["version"], "Original files:", STATE / old["original"])
            print("Changed or missing:", ", ".join(changed) or "none")
            return
        if changed and not args.force:
            raise RuntimeError("Changed or missing files: " + ", ".join(changed)
                               + ". Review them before retrying with --force.")
    backup = snapshot()
    print("Backup:", backup)
    try:
        if args.uninstall:
            restore(STATE / old["original"])
            MANIFEST.unlink()
        else:
            for key, dest in FILES.items():
                replace(stage / key, dest)
            record = {"version": VERSION, "paths": paths,
                      "original": old["original"] if old else backup.name,
                      "hashes": {key: digest(stage / key) for key in FILES}}
            new = stage / "installation.json"
            new.write_text(json.dumps(record, indent=2))
            replace(new, MANIFEST)
    except (Exception, KeyboardInterrupt):
        restore(backup)
        raise
    if args.uninstall:
        for directory in (THEME / "gtk-3.0", THEME):
            try:
                directory.rmdir()
            except OSError:
                pass
        print("Previous files restored. Backups retained.")
    else:
        print("Installed. Restart the VMware UI, then open VMware Modern or run", FILES["vmware-modern"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--check", action="store_true", help="test build without installing")
    modes.add_argument("--uninstall", action="store_true", help="restore pre-install files")
    modes.add_argument("--status", action="store_true", help="show installed version and changes")
    parser.add_argument("--force", action="store_true", help="back up and replace local modifications")
    args = parser.parse_args()
    if os.geteuid() == 0:
        raise RuntimeError("Run as a regular user without sudo.")
    if not all(p.is_absolute() for p in (DATA, HOME, STATE)) or ":" in str(DATA):
        raise RuntimeError("Use absolute paths and avoid ':' in XDG_DATA_HOME.")
    os.umask(0o077)
    with tempfile.TemporaryDirectory(prefix="vmware-modern-") as tmp:
        stage = Path(tmp)
        if not (args.status or args.uninstall):
            build(stage)
        if args.check:
            return
        if not STATE.exists() and (args.status or args.uninstall):
            print("No managed installation.")
            return
        STATE.mkdir(parents=True, exist_ok=True)
        with (STATE / "lock").open("a") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            change(args, stage)


if __name__ == "__main__":
    try:
        main()
    except (OSError, RuntimeError, subprocess.CalledProcessError, ValueError, KeyError) as error:
        sys.exit(f"VMwareModern: {error}")
