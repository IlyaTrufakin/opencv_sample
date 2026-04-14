# OpenCV Sample Project

Пример проекта на C++ с использованием OpenCV для работы с изображениями и видео.

## Структура

- `main.cpp` — демонстрация загрузки и просмотра изображения, захвата с веб-камеры и обработки видео.
- `CMakeLists.txt` — сборка проекта через CMake.

## Требования

- C++17
- OpenCV 4.x или выше
- CMake 3.10+
- Visual Studio 2022 / Build Tools с поддержкой C++

## Сборка

1. Установите CMake и добавьте его в PATH.
2. Установите OpenCV и запомните путь к `OpenCV_DIR`.

3. Установите OpenCV и запомните путь к `OpenCV_DIR`.
4. Создайте каталог сборки:

```powershell
cd opencv_sample
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 -DOpenCV_DIR="C:\path\to\opencv\build" ..
cmake --build . --config Release
```

3. Запустите бинарный файл:

```powershell
.\Release\OpenCVSample.exe path\to\image.jpg path\to\video.mp4
```

Если аргументы не переданы, проект запустит только камеру.

## Использование

- Аргумент 1: путь к изображению.
- Аргумент 2: путь к видеофайлу.

## Примечания

- Для работы с видео может понадобиться кодек `avc1` в системе.
- В Windows путь к OpenCV может выглядеть как `C:\opencv\build`.
