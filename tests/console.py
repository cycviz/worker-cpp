"""Проверка собранной консольной программы. Запуск из корня проекта."""
from datetime import date
from pathlib import Path
from subprocess import run

year = date.today().year
empty = "Сотрудников с таким стажем нет."
cases = [
    ("Пустой список", "0\n0\n", empty),
    ("Стаж равен порогу", f"1\nОрлов\nИ. С.\nМетодист\n78000\n{year-5}\n5\n", empty),
    ("Повторный ввод", f"1x\n1\n  \nОрлов\nИ. С.\nСтарший методист\n-7\n78000\n{year+1}\n{year-6}\n-1\n5\n", "Орлов"),
    ("Однофамильцы", f"2\nОрлов\nИ. С.\nДоцент\n1\n{year-1}\nОрлов\nП. П.\nИнженер\n2\n{year-2}\n0\n", "Орлов\nОрлов"),
    ("Прерывание ввода", "1\nОрлов\n", None),
]
for name, data, expected in cases:
    p = run([str(Path("worker").resolve())], input=data, capture_output=True,
            encoding="utf-8", timeout=5)
    if expected is None:
        ok = p.returncode == 1 and p.stderr.strip() == "Ввод прерван."
    else:
        ok = p.returncode == 0 and p.stdout.partition("Результат\n")[2].strip() == expected
    if name == "Повторный ввод":
        ok = ok and p.stdout.count("Введите целое") == 4 and "Пустое поле" in p.stdout
    if not ok:
        raise AssertionError((name, p.stdout, p.stderr))
    print("OK", name)
