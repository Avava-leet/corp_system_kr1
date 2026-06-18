# File Encryptor — Проект #26

Десктопное GUI-приложение на C++17 для шифрования и дешифрования файлов по паролю.  
Использует **OpenSSL AES-256-CBC** с деривацией ключа через **PBKDF2-SHA256**.

## Возможности

- Выбор любого файла через стандартный диалог проводника
- Шифрование файла по паролю (AES-256-CBC, случайная соль, 100 000 итераций PBKDF2)
- Дешифрование зашифрованного файла тем же паролем
- Сообщения об успехе/ошибке

## Стек

| Компонент | Версия |
|-----------|--------|
| C++ | 17 |
| Qt | 6 (Widgets) |
| OpenSSL | 3.x |
| CMake | ≥ 3.10 |
| Catch2 | v3.4.0 |
| Docker | — |

## Структура проекта

```
├── src/
│   ├── main.cpp          — точка входа Qt-приложения
│   ├── Encryptor.h/.cpp  — фасад шифрования (OpenSSL)
│   ├── CryptoContext.h/.cpp — RAII-обёртка над EVP_CIPHER_CTX
│   ├── FileManager.h/.cpp   — утилиты файлового ввода-вывода
│   └── MainWindow.h/.cpp    — главное окно Qt Widgets
├── tests/
│   ├── CMakeLists.txt
│   ├── test_encryptor.cpp   — unit-тесты Encryptor (Catch2)
│   ├── test_filemanager.cpp — unit-тесты FileManager (Catch2)
│   ├── scenario1.cpp        — сценарий: encrypt/decrypt round-trip
│   └── scenario2.cpp        — сценарий: обработка ошибок
├── CMakeLists.txt
├── Dockerfile
├── entrypoint.sh
└── README.md
```

## Сборка и запуск

### Через Docker (рекомендуется)

```bash
# Собрать образ
docker build -t file-encryptor .

# Запустить все тесты
docker run --rm file-encryptor tests

# Запустить GUI (Linux, требуется X-сервер)
docker run --rm \
  -e DISPLAY=$DISPLAY \
  -v /tmp/.X11-unix:/tmp/.X11-unix \
  file-encryptor app

# Запустить GUI (Windows, требуется VcXsrv / WSLg)
docker run --rm \
  -e DISPLAY=host.docker.internal:0 \
  file-encryptor app
```

### Локально (Linux / WSL)

```bash
# Зависимости (Ubuntu/Debian)
sudo apt install cmake g++ libssl-dev qt6-base-dev libgl-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel

# Запустить приложение
./build/file_encryptor

# Запустить тесты
./build/tests/test_encryptor
./build/tests/test_filemanager
./build/tests/scenario1
./build/tests/scenario2
```

### VS Code (локальная разработка на Windows)

1. Установить [Qt6 для Windows](https://www.qt.io/download-open-source)
2. Установить [CMake](https://cmake.org/download/)
3. Установить [MinGW-w64](https://www.mingw-w64.org/) или MSVC (Build Tools)
4. Установить расширения VS Code: **C/C++** и **CMake Tools**
5. Открыть папку PKS в VS Code → F7 (Build)

## Использованные библиотеки

| Библиотека | Назначение | Лицензия |
|------------|------------|----------|
| OpenSSL | AES-256-CBC, PBKDF2-SHA256 | OpenSSL/Apache 2.0 |
| Qt 6 | GUI (Widgets, QFileDialog) | LGPL 3.0 |
| Catch2 | Unit-тестирование | BSL-1.0 |
