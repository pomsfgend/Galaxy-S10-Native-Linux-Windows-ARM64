#!/usr/bin/env python3
"""POCKETNEX guided v9 workflow *dry-run*. Never writes/boots a phone.

Shows a proposed sequence, denied/unverified gates and manual prompts. It does
not implement deployment because the exact clean-device recipe is unverified.
The separately tested beginner-v9.py handles optional PC-only operations.
"""
import argparse
import json
import os
from pathlib import Path
import stat
import sys
import tempfile

MODEL = "SM-G973F / beyond1lte"
RELEASE = "7.2.0-rc2-gcf43bd497a47-fhandle-s10v9"
WINDOWS = "Windows пока не работает / Windows is not working yet (unavailable)."
SUPPORT = {"issues": "https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues",
           "telegram": "https://t.me/g2gb2b"}

# Historical prepared reference board only; not a universal target layout or
# partitioning recipe. Sizes are exact observed bytes of the fixed 50/50 GB
# split. No LBA starts, offsets, or partition-write actions are provided.
REFERENCE_MOCK = {
    "model": "SM-G973F", "device": "beyond1lte", "soc": "Exynos9820",
    "board": "EUR OPEN 26", "nominal_ram_gb": 8, "nominal_flash_gb": 128,
    "logical_sector_bytes": 4096, "total_logical_sectors": 31236096,
    "total_disk_bytes": 127943049216, "existing_linux_bytes": 49999249408,
    "existing_windows_bytes": 50000297984, "existing_layout_reviewed": True,
    "protected_entries_confirmed": True,
}


def assess_mock_geometry(observed):
    """Host fixture only. Never accepts a user-supplied receipt as live proof."""
    differing = [k for k, expected in REFERENCE_MOCK.items()
                 if type(observed.get(k)) is not type(expected) or observed.get(k) != expected]
    return {"status": "STOP_DIFFERENT_OR_UNVERIFIED_LAYOUT" if differing else "MOCK_REFERENCE_MATCH_ONLY",
            "differing_fields": differing, "nominal_linux_gb": 50, "nominal_windows_gb": 50,
            "automatic_resize": False, "actual_hardware_verified": False,
            "installation_allowed": False, "device_write": False}

# These are stage availability labels, not a claimed physical result.
# No stage grants installation authorization; no OS/device command is defined.
STAGES = (
    ("pc", "Подготовка ПК / PC preparation", "AVAILABLE_HOST", False,
     "У помощника уже есть проверка Python/Git/adb/GPG: beginner-v9.py status. "
     "Установку инструментов выбирает владелец, только официальные источники."),
    ("sources", "Получение источников / Source acquisition", "AVAILABLE_HOST", True,
     "Пункт 4 существующего помощника получает только закреплённый исторический Git source. "
     "Проверить lock, SHA и официальные подписи пакетов в linux-autobuilder; не заменять отсутствующие версии."),
    ("inputs", "Сверка ингредиентов / Ingredient verification", "AVAILABLE_PRIVATE_HOST", False,
     "Пункт 5/6 существующего помощника сверяет 4 локальных файла v9 с отдельно доверенным каталогом. "
     "Не смешивать версии. Не распространять OEM/закрытые компоненты."),
    ("build", "Сборка чистого комплекта / Clean build", "BLOCKED_UNVERIFIED_RECIPE", False,
     "Старый базовый builder отличается от exact v9. Нужен проверенный полный recipe, чистая rootfs с новым "
     "UUID, matching kernel+DTB+modules+initramfs и нормальный допускаемый загрузчик. Ничего не собирается."),
    ("owner", "Решение владельца и резервная копия / Owner and backup", "PENDING_MANUAL_EVIDENCE", True,
     "До будущих действий сохранить проверенную резервную копию и штатный путь восстановления; "
     "если официальный OEM unlock поддерживается, выполнить его только штатно владельцем, учитывая стирание данных. "
     "Не отключать защиту и не обходить блокировки."),
    ("recovery", "Идентификация телефона / Recovery identity", "AVAILABLE_READ_ONLY", True,
     "Пункт 2 существующего помощника читает модель на одном нормально авторизованном устройстве через ADB. "
     "Пункты 8/9 проверяют exact исторический ExtremeROM Nexus G973 custom Recovery: публичный закреплённый TAR "
     "и recovery member SHA на ПК. Это НЕ стандартный Team Win. Версия TWRP по ADB не доказывает байты установленной "
     "Recovery. Если exact SM-G973F/beyond1lte и live Recovery не подтверждены или нет обычного доступа — остановка. "
     "Автоматическую замену не выполняем до штатно проверенного clean-install маршрута и отдельного согласия."),
    ("layout", "Проверка хранилища и отката / Target and rollback", "BLOCKED_PHYSICAL_EVIDENCE", True,
     "Нужны exact G973F/beyond1lte/Exynos9820, проверенная ревизия платы, номинальные RAM/flash, реальный "
     "размер логического сектора/число секторов, весь текущий GPT и проверенный штатный откат. Фиксированный "
     "план Linux 50 ГБ и Windows 50 ГБ не растягивается на большие диски. 512 ГБ того же G973F требует отдельного "
     "доказательства; 1 ТБ/12 ГБ относится к другому варианту S10+, не допускать. Не копировать исторические LBA/GPT."),
    ("consent", "Отдельный выбор установки / Installation consent", "BLOCKED_UNVERIFIED_RECIPE", True,
     "Это экспериментальная сборка. Только после предыдущих проверок показать точный целевой раздел, "
     "возможную необратимую потерю данных, действия и откат владельцу, получить отдельное явное согласие. "
     "NEXT в этой симуляции НЕ является согласием на применение."),
    ("install", "Разметка и установка / Install", "BLOCKED_NO_DEVICE_WRITE_IMPLEMENTATION", True,
     "Команд записи нет. Нужен проверенный чистый путь установки и отдельное явное согласие на каждое изменение. "
     "Ни разметка, ни файл загрузчика, ни Recovery не изменяются."),
    ("boot", "Первый запуск / First boot", "BLOCKED_NO_REBOOT_IMPLEMENTATION", True,
     "После подтверждённой будущей установки — только согласованное аппаратное наблюдение и штатный откат. "
     "Сейчас не перезагружаем, результата загрузки не утверждаем."),
    ("report", "Отчёт / Report", "AVAILABLE_SIMULATION_ONLY", False,
     "Сохранить можно только состояние этой симуляции; прогресс обхода этапов не равен готовности прошивки."),
)


def audible_cue(stream=sys.stdout):
    """Best effort; never changes the user's mute/volume, never requires audio."""
    if os.name == "nt":
        try:
            import winsound
            winsound.MessageBeep(winsound.MB_ICONEXCLAMATION)
            return True
        except (ImportError, OSError, RuntimeError):
            pass
    if hasattr(stream, "isatty") and stream.isatty():
        stream.write("\a")
        stream.flush()
        return True
    return False


def walkthrough(*, interactive=False, audible=False, ask=input, out=print, cue=audible_cue):
    out("POCKETNEX — только симуляция этапов / DRY RUN, NOT AN INSTALLER")
    out(f"{MODEL}; {RELEASE}")
    out(WINDOWS)
    out("Экспериментальная сборка; будущая установка может завершиться ошибкой и потерей данных.")
    rows = []
    aborted = False
    for i, (key, title, status, manual, instruction) in enumerate(STAGES, start=1):
        out(f"[{i}/{len(STAGES)}] {title}: {status}")
        out(instruction)
        row = {"id": key, "availability": status, "manual_instruction": manual,
               "simulation_viewed": True, "executed": False,
               "expected": instruction, "observed": "instruction viewed; not executed"}
        rows.append(row)
        if manual:
            out("ВНИМАНИЕ / MANUAL STEP IN FUTURE. В сухом прогоне ничего не делайте на телефоне.")
            if audible:
                try: cue()
                except Exception: out("Звук недоступен; инструкция выше / audio unavailable.")
            if interactive:
                try:
                    ack = ask("NEXT — только перейти к следующей инструкции, другое — остановить: ")
                except (EOFError, KeyboardInterrupt):
                    ack = ""
                if ack.strip() != "NEXT":
                    aborted = True
                    break
    if len(rows) < len(STAGES):
        rows.extend({"id": s[0], "availability": s[2], "manual_instruction": s[3],
                     "simulation_viewed": False, "executed": False,
                     "expected": s[4], "observed": "not viewed; not executed"} for s in STAGES[len(rows):])
    report = {"status": "SIMULATION_STOPPED" if aborted else "SIMULATION_COMPLETE_NOT_INSTALL_READY",
              "model": MODEL, "release": RELEASE, "stages": rows,
              "dry_run": True, "installation_allowed": False, "device_write": False,
              "reboot": False, "windows_available": False,
              "fixed_nominal_allocation_gb": {"Linux": 50, "Windows_reserved_not_working": 50},
              "automatic_resize": False, "actual_geometry_verified": False,
              "stage_id": "guided-plan", "code": "DRY_RUN_STOPPED" if aborted else "DRY_RUN_VIEWED",
              "log_path": "REPORT.json (only when explicitly saved)", "support": SUPPORT}
    out(report["status"])
    out("Установка не выполнена, ни один аппаратный этап не пройден / No install or phone test performed.")
    out("Support / помощь: " + SUPPORT["issues"] + " | " + SUPPORT["telegram"])
    return report


def save_report(report, parent=None):
    # A new PC home directory only. Default avoids input paths masquerading as targets.
    parent = Path.home() if parent is None else Path(parent)
    absolute = parent.absolute()
    if absolute == Path(absolute.anchor) or not absolute.is_dir():
        raise ValueError("Report parent must be an ordinary PC directory.")
    for path in (absolute, *absolute.parents):
        metadata = path.lstat()
        if stat.S_ISLNK(metadata.st_mode) or getattr(metadata, "st_file_attributes", 0) & 0x400:
            raise ValueError("Symbolic links and Windows reparse points are not accepted.")
    # Keep dry-run output in a fresh ordinary host folder, never any phone/device path.
    if os.name == "nt":
        import ctypes
        if ctypes.windll.kernel32.GetDriveTypeW(str(absolute.anchor)) != 3:
            raise ValueError("Report parent must be on a local fixed PC disk.")
    elif str(absolute).startswith(("/dev/", "/sys/", "/proc/", "/run/media/", "/media/", "/mnt/")):
        raise ValueError("Report parent must be a regular PC directory.")
    out = Path(tempfile.mkdtemp(prefix="POCKETNEX-v9-guided-dry-run-", dir=absolute)) / "REPORT.json"
    with out.open("x", encoding="utf-8", newline="\n") as f:
        json.dump(report, f, ensure_ascii=False, indent=2)
        f.write("\n")
    return out


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--interactive", action="store_true", help="pause for NEXT at simulated manual steps")
    p.add_argument("--audible", action="store_true", help="optional beep at simulated manual steps")
    p.add_argument("--report", action="store_true", help="only save simulation JSON to a new PC home folder")
    p.add_argument("--mock-geometry", action="store_true", help="show reference and mismatched geometry fixtures, not a live check")
    args = p.parse_args(argv)
    if args.mock_geometry:
        fixtures = {"historical_reference": REFERENCE_MOCK,
                    "larger_g973f_unvalidated": {**REFERENCE_MOCK, "nominal_flash_gb": 512},
                    "wrong_s10plus_1TB": {**REFERENCE_MOCK, "model": "SM-G975F", "device": "beyond2lte", "nominal_flash_gb": 1024, "nominal_ram_gb": 12},
                    "wrong_geometry": {**REFERENCE_MOCK, "logical_sector_bytes": 512},
                    "unknown_protected_layout": {**REFERENCE_MOCK, "protected_entries_confirmed": False}}
        print("SYNTHETIC GEOMETRY FIXTURES ONLY; NO HARDWARE CHECK")
        print(json.dumps({name: assess_mock_geometry(data) for name, data in fixtures.items()}, indent=2))
    report = walkthrough(interactive=args.interactive, audible=args.audible)
    if args.report:
        try: print("Simulation JSON:", save_report(report))
        except (OSError, ValueError) as err:
            print(json.dumps({"status": "STOP", "stage_id": "report", "code": "REPORT_WRITE_STOP",
                              "model": MODEL, "release": RELEASE, "expected": "new ordinary PC report folder",
                              "observed": "simulation report could not be saved", "log_path": "none",
                              "support": SUPPORT}, ensure_ascii=False, indent=2), file=sys.stderr)
            return 2
    # Never indicate success for installation. Return 0 means only completed dry-run.
    return 2 if report["status"] == "SIMULATION_STOPPED" else 0


if __name__ == "__main__":
    raise SystemExit(main())
