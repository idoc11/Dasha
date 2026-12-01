# Лабораторная работа: измерение характеристик кода (C++)

Студентка: Красовская Дарья Дмитриевна, СИП-313/24.

- `src/` – исследуемый проект (DataProcessor, Validator, Reporter, Application, main).
- `refactored/` – DataProcessor.cpp и Reporter.cpp после рефакторинга.
- `CMakeLists.txt` – открывается в Visual Studio («Файл → Открыть → CMake») и в Eclipse CDT.
- `tools/metrics.py` – метрики Холстеда и индекс сопровождаемости (нужен `pip install lizard`).
- `reports/` – отчёты lizard, CCCC и metrics.csv.
- `Отчёт ЛР – метрики кода (Красовская Д.Д.).docx` – отчёт.

Сборка и проверка: `cmake -S . -B build && cmake --build build && ./build/metrics_lab`.

Перед сдачей: снять метрики в Visual Studio (CppDepend) и Eclipse (Metriculator/CodeMR),
вставить снимки экрана на места рисунков 1 и 2 и сверить значения, выделенные жёлтым.
