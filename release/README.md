# Готовая программа для Windows

`SEO_LoadSimulator_exe.zip` – собранный `SEO_LoadSimulator.exe` (Windows 10/11, 64-бит,
.NET устанавливать не нужно), SQL-скрипты базы, файл «доступ» и инструкция «Как запустить».
Нужен только Microsoft SQL Server 2017+ (подходит бесплатный SQL Server Express).

Сборка из исходников (папка `SEO_LoadSimulator_v2`), в Windows:
`dotnet publish -c Release -r win-x64 --self-contained -p:PublishSingleFile=true -p:IncludeNativeLibrariesForSelfExtract=true -p:EnableCompressionInSingleFile=true`
