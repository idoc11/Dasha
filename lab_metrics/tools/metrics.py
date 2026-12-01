"""Контрольный расчёт метрик C++-кода по методам.

CCN и NLOC берутся из анализатора lizard; метрики Холстеда
считаются по лексемам тела метода; индекс сопровождаемости -
по формуле, принятой в Visual Studio:
MI = max(0, (171 - 5.2 ln V - 0.23 CC - 16.2 ln LOC) * 100 / 171).
Запуск: python tools/metrics.py src refactored > metrics.csv
"""
import csv
import math
import re
import sys

import lizard

KEYWORDS = {
    "if", "else", "for", "while", "do", "switch", "case", "default",
    "break", "continue", "return", "throw", "try", "catch", "const",
    "bool", "double", "int", "void", "char", "auto", "using", "struct",
    "namespace", "new", "delete", "sizeof", "static", "true", "false",
}
LITERAL_KW = {"true", "false", "nullptr"}
TOKEN = re.compile(
    r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\''
    r"|\d+(?:\.\d*)?(?:[eE][-+]?\d+)?|[A-Za-z_]\w*"
    r"|::|->|<<|>>|<=|>=|==|!=|&&|\|\||\+\+|--|\+=|-=|\*=|/="
    r"|[{}()\[\];,.<>+\-*/%=!&|?:~^]"
)


def halstead(code):
    ops, opnds = [], []
    for t in TOKEN.findall(code):
        if t in LITERAL_KW:
            opnds.append(t)
        elif t in KEYWORDS or not re.match(r'[\w"\']', t):
            # скобки ) ] } учитываются вместе с открывающими
            if t not in ")]}":
                ops.append(t)
        else:
            opnds.append(t)
    n1, n2 = len(set(ops)), len(set(opnds))
    N1, N2 = len(ops), len(opnds)
    n, N = n1 + n2, N1 + N2
    V = N * math.log2(n) if n > 1 else 0.0
    D = n1 / 2 * N2 / n2 if n2 else 0.0
    return n1, n2, N1, N2, V, D, D * V, V / 3000


def main(paths):
    files = lizard.analyze(paths, exts=lizard.get_extensions([]))
    w = csv.writer(sys.stdout)
    w.writerow(["file", "function", "NLOC", "CCN", "params", "n1",
                "n2", "N1", "N2", "V", "D", "E", "B", "MI"])
    for f in files:
        lines = open(f.filename, encoding="utf-8").read().split("\n")
        for fn in f.function_list:
            body = "\n".join(lines[fn.start_line - 1:fn.end_line])
            body = re.sub(r"//.*", "", body)
            n1, n2, N1, N2, V, D, E, B = halstead(body)
            loc = fn.nloc
            mi = (171 - 5.2 * math.log(V) - 0.23 * fn.cyclomatic_complexity
                  - 16.2 * math.log(loc)) * 100 / 171
            w.writerow([f.filename, fn.name, loc, fn.cyclomatic_complexity,
                        fn.parameter_count, n1, n2, N1, N2, round(V, 1),
                        round(D, 1), round(E), round(B, 3),
                        round(max(0.0, mi))])


if __name__ == "__main__":
    main(sys.argv[1:] or ["src"])
